# CRISTIANSINVOZ — VOX CLEAN PRO

Plugin AU + VST3 para Logic Pro y otros DAW compatibles.

## Objetivo
Insertar el plugin directamente en cualquier pista vocal y ayudar a reducir reverberación, colas de sala y ecos ya impresos en el audio, conservando la voz lo más natural posible.

## Estado actual
**Prototipo inicial (no es todavía una versión final de eliminación de reverb/eco).** El repositorio contiene la estructura JUCE, interfaz y parámetros iniciales. La separación de reverberación y ecos impresos requiere desarrollo DSP específico, pruebas con voces reales y validación auditiva. Ningún algoritmo puede garantizar una eliminación perfecta en todos los archivos.

## Formatos
- AU (Logic Pro en macOS)
- VST3

## Requisitos
- macOS
- Xcode / Command Line Tools
- CMake
- JUCE 8 (descargado localmente o disponible como submódulo)

## Compilar
Desde la raíz del proyecto:

```bash
cmake -S . -B build -DJUCE_PATH=/ruta/a/JUCE
cmake --build build --config Release
```

Los artefactos se generan en `build/CRISTIANSINVOZ_artefacts/Release/`.

> La compilación, instalación y firma del componente AU deben realizarse en un Mac. GitHub guarda el código fuente, no instala el plugin en Logic automáticamente.

## Controles previstos
- Reverb Reduce
- Echo Reduce
- Room Reduce
- Voice Preserve
- Mix / Output

## Licencia
Por definir antes de distribuir binarios.
