# Sistema de Gestión de Reparación y Mantenimiento de Vehículos

## 1. Descripción del proyecto

Este proyecto consiste en el diseño y desarrollo de un sistema digital para organizar las actividades de un taller de reparación y mantenimiento de vehículos.

## 2. Objetivo general

Desarrollar un sistema que facilite la administración de clientes, vehículos, órdenes de servicio, diagnósticos, reparaciones, repuestos, facturas y pagos.

## 3. Problema que resuelve

El sistema busca reducir los problemas relacionados con el registro manual y desorganizado de la información de un taller, facilitando el seguimiento de las reparaciones y el control de las operaciones.

## 4. Funcionalidades principales

- Registro de clientes y vehículos.
- Gestión de órdenes de servicio.
- Registro de diagnósticos y reparaciones.
- Control de repuestos.
- Gestión de facturas y pagos.
- Validación de datos de las órdenes de servicio.
- Seguimiento del estado de las reparaciones.

Estas funcionalidades forman parte del alcance previsto del sistema y deben implementarse y probarse según el avance del proyecto.

## 5. Arquitectura seleccionada

Se propone una arquitectura por capas compuesta por:

- **Capa de presentación:** interfaz utilizada por los usuarios.
- **Capa de negocio:** reglas y validaciones del sistema.
- **Capa de servicios:** coordinación de las operaciones del taller.
- **Capa de datos:** almacenamiento y consulta de la información.

## 6. Organización del frontend y backend

### Frontend

El frontend será responsable de la interfaz de usuario. Permitirá registrar y consultar clientes, vehículos y órdenes de servicio, mostrar información y presentar mensajes de validación.

### Backend

El backend procesará las solicitudes del frontend, aplicará las reglas del negocio, validará los datos y gestionará las operaciones relacionadas con la base de datos.

### Comunicación entre ambos componentes

Se propone utilizar una API mediante solicitudes HTTP e intercambio de información en formato JSON. El frontend enviará las solicitudes y el backend procesará cada petición y devolverá una respuesta.

La implementación concreta de esta comunicación queda pendiente de confirmar según las tecnologías seleccionadas para el proyecto.

## 7. Herramientas utilizadas

- GitHub para alojar el repositorio y controlar los cambios.
- GitHub Projects para organizar y dar seguimiento a las tareas.
- GitHub Issues para registrar incidencias y actividades pendientes.
- Visual Paradigm Online para elaborar diagramas UML y de arquitectura.

## 8. Registro de cinco avances del proyecto

1. Organización de las tareas mediante GitHub Projects.
2. Registro y seguimiento de actividades mediante GitHub Issues.
3. Elaboración de un diagrama de arquitectura por capas.
4. Documentación de diagramas de casos de uso, actividades, secuencia y clases.
5. Identificación de tareas pendientes relacionadas con las pruebas y la validación de datos.

## 9. Estado actual del proyecto

El proyecto se encuentra en etapa de diseño, documentación y desarrollo progresivo. Se han organizado tareas y documentado modelos y componentes del sistema. La implementación funcional, las pruebas y la validación integral deben completarse según el avance real del proyecto.

## 10. Próximos pasos

1. Revisar los requisitos y modelos del sistema.
2. Definir la estructura del frontend y backend.
3. Diseñar y validar la base de datos.
4. Implementar las funcionalidades prioritarias.
5. Realizar pruebas y corregir errores.
6. Documentar los cambios mediante commits en GitHub.

## 12. Registro de cambios y avances del proyecto

### Cambio 1. Organización de tareas
Se organizaron las actividades del proyecto mediante GitHub Projects, distribuyendo las tareas según su estado de avance.

### Cambio 2. Seguimiento de incidencias
Se utilizaron GitHub Issues para registrar actividades, identificar trabajos pendientes y facilitar su seguimiento.

### Cambio 3. Documentación de la arquitectura
Se elaboró un diagrama de arquitectura por capas mediante Visual Paradigm Online, identificando los componentes principales del sistema.

### Cambio 4. Modelado del sistema
Se documentaron diagramas UML de casos de uso, actividades, secuencia y clases para representar los procesos y la estructura propuesta.

### Cambio 5. Planificación de pruebas y validaciones
Se identificaron actividades relacionadas con las pruebas del registro de órdenes de servicio y la validación de los datos, para dar seguimiento a los aspectos pendientes del sistema.
## 11. Control de versiones

Las modificaciones del proyecto se registrarán mediante commits con mensajes descriptivos, permitiendo identificar los cambios realizados y mantener un historial de las actualizaciones.

Repositorio: https://github.com/rosadejesusjosefina19-bot/Sistema-Gestion-Reparacion-Mantenimiento-Vehiculos

Los cambios de documentación se gestionan mediante commits descriptivos y revisión antes de su integración.
feature/gestion-configuracion
