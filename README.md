# Solución Completa - Práctica Taller Mecánico

## Descripción

Esta es la solución completa de la práctica de Programación I para el sistema de gestión de taller mecánico. Todos los ejercicios (1-13) están implementados correctamente.

## Archivos Incluidos

### Archivos de Cabecera (.h)
- `exceptions.h` - Excepciones personalizadas
- `LinkedList.h` - Lista enlazada genérica con templates (Ejercicios 1 y 2)
- `Person.h` - Clase abstracta Person (Ejercicio 3)
- `Client.h` - Clase Client (Ejercicio 4)
- `Mechanic.h` - Clase Mechanic
- `Vehicle.h` - Clase abstracta Vehicle (Ejercicio 5)
- `ElectricVehicle.h` - Clase ElectricVehicle
- `CombustionVehicle.h` - Clase CombustionVehicle (Ejercicio 6)
- `ClientVehicleRelation.h` - Relación Cliente-Vehículo
- `Repair.h` - Clase Repair con arreglos dinámicos (Ejercicio 7)
- `TallerSystem.h` - Sistema principal (Ejercicios 8-13)

### Archivo Principal
- `main.cpp` - Programa principal con menú interactivo

## Instrucciones para Visual Studio 2022

### Opción 1: Crear Proyecto desde Cero

1. Abrir Visual Studio 2022 Community Edition
2. Crear un nuevo proyecto: **File > New > Project**
3. Seleccionar **"Empty Project"** en C++
4. Nombrar el proyecto (ejemplo: "TallerMecanico")
5. Una vez creado el proyecto:
   - Click derecho en **"Source Files"** > **Add > Existing Item...**
   - Agregar `main.cpp`
   - Click derecho en **"Header Files"** > **Add > Existing Item...**
   - Agregar todos los archivos `.h`
6. Configurar el proyecto para C++11 o superior:
   - Click derecho en el proyecto > **Properties**
   - En **C/C++ > Language > C++ Language Standard**
   - Seleccionar **ISO C++14 Standard** o superior
7. Compilar: **Build > Build Solution** (o presionar F7)
8. Ejecutar: **Debug > Start Without Debugging** (o presionar Ctrl+F5)

### Opción 2: Compilar Todos los Archivos Juntos

Si prefieres no usar un proyecto, puedes compilar directamente desde el Developer Command Prompt:

1. Abrir **Developer Command Prompt for VS 2022**
2. Navegar al directorio con los archivos
3. Ejecutar:
   ```
   cl /EHsc /std:c++14 main.cpp
   ```
4. Ejecutar el programa:
   ```
   main.exe
   ```

## Características Implementadas

### Herencia y Clases Abstractas
- `Person` (abstracta) → `Client`, `Mechanic`
- `Vehicle` (abstracta) → `ElectricVehicle`, `CombustionVehicle`

### Gestión de Memoria Dinámica
- Uso correcto de `new` y `delete`
- Arreglo dinámico en `Repair` para IDs de mecánicos
- Destructores que liberan toda la memoria

### Templates
- Clase `Node<T>` genérica
- Clase `LinkedList<T>` genérica

### Excepciones
- Jerarquía de excepciones personalizada
- Manejo con `try-catch-throw`
- Validaciones en múltiples operaciones

### Encapsulación
- Todos los atributos son `private`
- Acceso mediante getters/setters apropiados

## Funcionalidades del Sistema

1. **Registrar Cliente** - Con crédito máximo
2. **Registrar Mecánico** - Con especialidad (Eléctrico/Combustión)
3. **Registrar Vehículo Eléctrico** - Con carga y autonomía
4. **Registrar Vehículo de Combustión** - Con capacidad de tanque
5. **Crear Reparación** - Con validación de especialidad mecánico-vehículo
6. **Completar Reparación** - Cambiar estado a "Completada"
7. **Listar Clientes** - Con conteo de vehículos
8. **Listar Mecánicos** - Con especialidad
9. **Listar Vehículos** - Todos los registrados
10. **Listar Reparaciones** - Con detalles completos
11. **Listar Relaciones** - Cliente-Vehículo

## Casos de Prueba Recomendados

### Prueba 1: Registro Básico
1. Registrar 2 clientes
2. Registrar 2 mecánicos (uno eléctrico, uno combustión)
3. Listar clientes y mecánicos

### Prueba 2: Vehículos
1. Registrar vehículo eléctrico para cliente 1
2. Registrar vehículo combustión para cliente 2
3. Intentar registrar vehículo para cliente inexistente (debe fallar)
4. Listar vehículos

### Prueba 3: Reparaciones
1. Crear reparación con mecánico de especialidad correcta
2. Intentar crear reparación con mecánico de especialidad incorrecta (debe fallar)
3. Completar una reparación
4. Listar reparaciones

### Prueba 4: Integridad
1. Verificar conteo de vehículos por cliente
2. Verificar relaciones cliente-vehículo
3. Verificar que no hay fugas de memoria (ejecutar múltiples veces)

## Notas Importantes

- El código sigue las buenas prácticas solicitadas:
  - Código en inglés
  - camelCase para funciones y variables
  - PascalCase para clases
  - Comentarios mínimos
- No se utilizan contenedores STL (excepto `std::string`)
- Toda la memoria se gestiona manualmente
- Las listas son implementaciones propias con templates

## Solución de Problemas Comunes

### Error: "Cannot open include file"
- Asegúrate de que todos los archivos `.h` estén en el mismo directorio que `main.cpp`
- O agrégalos al proyecto correctamente

### Error de Compilación en dynamic_cast
- Asegúrate de que el proyecto tiene **RTTI** habilitado
- En Properties > C/C++ > Language > Enable Run-Time Type Information: **Yes**

### Warnings sobre conversiones
- Son normales y no afectan la funcionalidad
- Se pueden ignorar o corregir con casts explícitos

## Autor

Solución de ejemplo para la Práctica de Programación I.
