#include <iostream>
#include <memory>
#include <string>
#include <cmath>
#include <stdexcept>
#include <limits>

using namespace std;

// ======================================
// DATOS DEL SERVICIO
// ======================================

struct DatosServicio {
    double horasManoObra;
    double tarifaHora;
    double costoMateriales;
};

// ======================================
// VALIDACION CENTRALIZADA
// ======================================

void validarDatos(const DatosServicio& datos) {
    if (!isfinite(datos.horasManoObra) ||
        !isfinite(datos.tarifaHora) ||
        !isfinite(datos.costoMateriales) ||
        datos.horasManoObra < 0 ||
        datos.tarifaHora < 0 ||
        datos.costoMateriales < 0) {

        throw invalid_argument(
            "Los datos deben ser finitos y no negativos."
        );
    }
}

// ======================================
// NUEVO METODO EXTRAIDO: SUBTOTAL
// ======================================

double calcularSubtotal(const DatosServicio& datos) {
    validarDatos(datos);

    return (datos.horasManoObra * datos.tarifaHora)
           + datos.costoMateriales;
}

// ======================================
// INTERFAZ STRATEGY
// ======================================

class EstrategiaCosto {
public:
    virtual double calcularCosto(
        const DatosServicio& datos
    ) const = 0;

    virtual string nombre() const = 0;

    virtual ~EstrategiaCosto() = default;
};

// ======================================
// ESTRATEGIA DIAGNOSTICO
// ======================================

class EstrategiaDiagnostico : public EstrategiaCosto {
public:
    double calcularCosto(
        const DatosServicio&
    ) const override {
        return 500.00;
    }

    string nombre() const override {
        return "Diagnostico";
    }
};

// ======================================
// ESTRATEGIA MANTENIMIENTO
// ======================================

class EstrategiaMantenimiento : public EstrategiaCosto {
public:
    double calcularCosto(
        const DatosServicio& datos
    ) const override {
        return calcularSubtotal(datos);
    }

    string nombre() const override {
        return "Mantenimiento preventivo";
    }
};

// ======================================
// ESTRATEGIA REPARACION
// ======================================

class EstrategiaReparacion : public EstrategiaCosto {
public:
    double calcularCosto(
        const DatosServicio& datos
    ) const override {

        return calcularSubtotal(datos) * 1.15;
    }

    string nombre() const override {
        return "Reparacion correctiva";
    }
};

// ======================================
// CONTEXTO: ORDEN DE SERVICIO
// ======================================

class OrdenServicio {
private:
    int numero;
    string descripcion;
    shared_ptr<EstrategiaCosto> estrategia;

    // Metodo privado para centralizar la validacion
    static void validarEstrategia(
        const shared_ptr<EstrategiaCosto>& nueva
    ) {
        if (!nueva) {
            throw invalid_argument(
                "La estrategia no puede ser nula."
            );
        }
    }

public:
    OrdenServicio(
        int num,
        const string& desc,
        shared_ptr<EstrategiaCosto> inicial
    ) : numero(num),
        descripcion(desc) {

        validarEstrategia(inicial);
        estrategia = inicial;
    }

    void cambiarEstrategia(
        shared_ptr<EstrategiaCosto> nueva
    ) {
        validarEstrategia(nueva);
        estrategia = nueva;
    }

    double calcularTotal(
        const DatosServicio& datos
    ) const {
        return estrategia->calcularCosto(datos);
    }

    string tipoServicio() const {
        return estrategia->nombre();
    }
};

// ======================================
// FUNCIONES DE PRUEBA
// ======================================

void exigir(bool condicion, const string& mensaje) {
    if (!condicion) {
        throw runtime_error(mensaje);
    }
}

bool aproximadamenteIgual(double a, double b) {
    return abs(a - b) < 0.001;
}

// ======================================
// EJECUTOR DE PRUEBAS
// ======================================

int main() {
    DatosServicio datos = {2.0, 750.0, 1200.0};

    int aprobadas = 0;
    const int total = 7;

    cout << "====================================\n";
    cout << " PRUEBAS DE REGRESION - REFACTORIZACION\n";
    cout << "====================================\n\n";

    // CP-01 DIAGNOSTICO
    try {
        EstrategiaDiagnostico diagnostico;

        exigir(
            aproximadamenteIgual(
                diagnostico.calcularCosto(datos), 500.0
            ),
            "Costo incorrecto"
        );

        cout << "[APROBADA] CP-01 Diagnostico: RD$500\n";
        aprobadas++;
    } catch (...) {
        cout << "[FALLIDA] CP-01 Diagnostico\n";
    }

    // CP-02 MANTENIMIENTO
    try {
        EstrategiaMantenimiento mantenimiento;

        exigir(
            aproximadamenteIgual(
                mantenimiento.calcularCosto(datos), 2700.0
            ),
            "Costo incorrecto"
        );

        cout << "[APROBADA] CP-02 Mantenimiento: RD$2700\n";
        aprobadas++;
    } catch (...) {
        cout << "[FALLIDA] CP-02 Mantenimiento\n";
    }

    // CP-03 REPARACION
    try {
        EstrategiaReparacion reparacion;

        exigir(
            aproximadamenteIgual(
                reparacion.calcularCosto(datos), 3105.0
            ),
            "Costo incorrecto"
        );

        cout << "[APROBADA] CP-03 Reparacion: RD$3105\n";
        aprobadas++;
    } catch (...) {
        cout << "[FALLIDA] CP-03 Reparacion\n";
    }

    // CP-04 VALIDACION DE DATOS NEGATIVOS
    try {
        EstrategiaMantenimiento mantenimiento;
        DatosServicio incorrectos = {2.0, 750.0, -1.0};

        bool rechazado = false;

        try {
            mantenimiento.calcularCosto(incorrectos);
        } catch (const invalid_argument&) {
            rechazado = true;
        }

        exigir(rechazado, "No rechazo datos negativos");

        cout << "[APROBADA] CP-04 Datos negativos\n";
        aprobadas++;
    } catch (...) {
        cout << "[FALLIDA] CP-04 Datos negativos\n";
    }

    // CP-05 INTEGRACION Y CAMBIO DE ESTRATEGIA
    try {
        auto mantenimiento =
            make_shared<EstrategiaMantenimiento>();

        OrdenServicio orden(
            1001,
            "Cambio de aceite y revision general",
            mantenimiento
        );

        exigir(
            aproximadamenteIgual(
                orden.calcularTotal(datos), 2700.0
            ),
            "Calculo inicial incorrecto"
        );

        orden.cambiarEstrategia(
            make_shared<EstrategiaReparacion>()
        );

        exigir(
            orden.tipoServicio() == "Reparacion correctiva",
            "No cambio la estrategia"
        );

        exigir(
            aproximadamenteIgual(
                orden.calcularTotal(datos), 3105.0
            ),
            "Calculo final incorrecto"
        );

        cout << "[APROBADA] CP-05 Integracion\n";
        aprobadas++;
    } catch (...) {
        cout << "[FALLIDA] CP-05 Integracion\n";
    }

    // CP-06 RECHAZO DE VALORES NO FINITOS
    try {
        EstrategiaMantenimiento mantenimiento;
        DatosServicio incorrectos = {
            2.0, 750.0, numeric_limits<double>::infinity()
        };

        bool rechazado = false;

        try {
            mantenimiento.calcularCosto(incorrectos);
        } catch (const invalid_argument&) {
            rechazado = true;
        }

        exigir(rechazado, "No rechazo valor infinito");

        cout << "[APROBADA] CP-06 Valores no finitos\n";
        aprobadas++;
    } catch (...) {
        cout << "[FALLIDA] CP-06 Valores no finitos\n";
    }

    // CP-07 RECHAZO DE ESTRATEGIA NULA AL CAMBIAR
    try {
        auto mantenimiento =
            make_shared<EstrategiaMantenimiento>();

        OrdenServicio orden(1003, "Revision", mantenimiento);

        bool rechazado = false;

        try {
            orden.cambiarEstrategia(nullptr);
        } catch (const invalid_argument&) {
            rechazado = true;
        }

        exigir(rechazado, "No rechazo estrategia nula");

        exigir(
            aproximadamenteIgual(
                orden.calcularTotal(datos), 2700.0
            ),
            "La estrategia original fue alterada"
        );

        cout << "[APROBADA] CP-07 Estrategia nula\n";
        aprobadas++;
    } catch (...) {
        cout << "[FALLIDA] CP-07 Estrategia nula\n";
    }

    // RESUMEN FINAL
    cout << "\n====================================\n";
    cout << " RESULTADO FINAL\n";
    cout << "====================================\n";

    cout << "Pruebas aprobadas: "
         << aprobadas << "/" << total << endl;

    if (aprobadas == total) {
        cout << "ESTADO: TODAS LAS PRUEBAS APROBADAS\n";
    } else {
        cout << "ESTADO: HAY PRUEBAS FALLIDAS\n";
    }

    cout << "====================================\n";

    return (aprobadas == total) ? 0 : 1;
}

