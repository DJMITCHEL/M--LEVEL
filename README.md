# M-LEVEL - Auto Gain Staging (DJ MICHEL AUDIO TOOLS)

Plugin VST3 (JUCE 8 / C++20) para Windows 64 bits y FL Studio.

## Compilar con GitHub Actions
1. Sube todo el contenido de esta carpeta (incluida `.github/`) a la rama `main` de un repositorio.
2. Pestaña **Actions** > "Build M-LEVEL VST3" (se lanza solo al hacer push; tambien con "Run workflow").
3. Cuando termine, descarga el artefacto **M-LEVEL-VST3-Windows**.

## Instalar
Copia la carpeta `M-LEVEL.vst3` a `C:\Program Files\Common Files\VST3\` y en FL Studio:
Options > Manage plugins > Find installed plugins.

## Compilar en local (Visual Studio 2022)
    cmake -S . -B build -G "Visual Studio 17 2022" -A x64
    cmake --build build --config Release
