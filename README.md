# Registro de estudiantes y calificaciones

Programa de consola en C++ para registrar estudiantes, ingresar y modificar sus calificaciones y generar un reporte de notas finales. Los datos se guardan en archivos de texto, así que se conservan entre ejecuciones.

Es el **Proyecto 2** del curso **00831 Introducción a la Programación** de la Universidad Estatal a Distancia (UNED, Costa Rica), segundo cuatrimestre de 2025.

## Funcionalidades

El menú principal tiene 7 opciones:

1. **Registrar estudiante:** cédula, nombre completo, provincia, cantón, distrito, edad y género.
2. **Ingresar calificaciones:** hasta 3 materias por estudiante.
3. **Modificar datos del estudiante:** edad y lugar de residencia.
4. **Modificar notas** de una materia.
5. **Eliminar** un estudiante y todas sus notas.
6. **Reporte** de estudiantes con su promedio y estado por materia.
7. **Salir.**

Validaciones:

- La cédula debe tener exactamente 10 dígitos y no puede repetirse.
- La edad debe estar entre 18 y 100.
- Las notas deben estar entre 0 y 100.
- No se aceptan campos vacíos, y las respuestas de confirmación tienen que ser S o N.

## Cálculo del promedio

| Rubro      | Peso |
|------------|------|
| Proyecto 1 | 10 % |
| Proyecto 2 | 20 % |
| Ensayo     | 30 % |
| Foro       | 10 % |
| Defensa    | 30 % |

El promedio se calcula en escala de 0 a 100 y determina el estado:

| Promedio      | Estado     |
|---------------|------------|
| 70 o más      | Aprobó     |
| De 50 a 69.99 | Reposición |
| Menos de 50   | Reprobó    |

## Requisitos

- Un compilador de C++17: GCC, Clang o MSVC.
- [CMake](https://cmake.org/) 3.16 o superior. Es opcional.

Funciona en **Windows, macOS y Linux**.

## Compilar y ejecutar

### Con CMake

```bash
cmake -S . -B build
cmake --build build
./build/registro_estudiantes
```

En Windows el ejecutable queda en `build\Debug\registro_estudiantes.exe`.

### Sin CMake

```bash
g++ -std=c++17 -Wall src/main.cpp -o registro_estudiantes
./registro_estudiantes
```

## Archivos de datos

El programa lee y escribe dos archivos en la carpeta desde donde se ejecuta. En ambos, los campos van separados por `;` y hay un registro por línea.

**`estudiantes.txt`**

```
cedula;nombre completo;provincia;cantón;distrito;edad;género
```

El género se guarda como número: `1` = Masculino, `2` = Femenino, `3` = Otro.

**`notas.txt`**

```
cedula;materia;proyecto1;proyecto2;ensayo;foro;defensa;promedio;estado
```

En [`datos/ejemplo/`](datos/ejemplo) hay archivos con datos inventados. Para probar el programa con ellos:

```bash
cp datos/ejemplo/*.txt .
```

Los archivos `estudiantes.txt` y `notas.txt` de la raíz están excluidos en `.gitignore`. Así no se suben por error datos personales reales.

## Estructura del proyecto

```
.
├── src/main.cpp              # Código fuente
├── datos/ejemplo/            # Datos de prueba ficticios
├── CMakeLists.txt            # Configuración de compilación
└── .github/workflows/        # Compilación automática (CI) en Linux, macOS y Windows
```

## Autor

César Antonio Rodríguez Solórzano ([@caesar347](https://github.com/caesar347))

## Licencia

Este proyecto se distribuye bajo la licencia MIT. Consulta el archivo [LICENSE](LICENSE).
