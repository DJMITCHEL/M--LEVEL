# M-LEVEL - AUTO GAIN STAGING VST3 Plugin

Plugin de auto gain staging desarrollado para DJ MICHEL por [Tu Nombre]. Formato VST3 para Windows 64 bits.

## Estructura del Proyecto

```
M-LEVEL/
├── Source/
│   ├── PluginProcessor.h         # Procesador principal del plugin
│   ├── PluginProcessor.cpp       # Implementación del procesador DSP
│   ├── PluginEditor.h            # Editor/interfaz gráfica
│   ├── PluginEditor.cpp          # Implementación de la UI
│   ├── FxParams.h                # Definición de parámetros
│   ├── FxParams.cpp              # Implementación de parámetros
│   ├── UI/                       # Componentes de interfaz
│   │   ├── UI.h
│   │   ├── UI.cpp
│   │   ├── GainKnob.h/.cpp
│   │   ├── TargetKnob.h/.cpp
│   │   ├── LevelMeter.h/.cpp
│   ├── Processing/               # Motor DSP
│   │   ├── LevelDetector.h/.cpp  # Detección de nivel RMS/Peak
│   │   ├── GainEngine.h/.cpp     # Motor de ganancia con smoothing
│   │   └── AutoGain.cpp/.h       # Algoritmo AUTO gain staging
│   └── Parameters/
│       └── FxParams.h            # Parámetros del plugin
└── README.md                     # Este archivo
```

## Parámetros del Plugin

| Parámetro | Rango | Valor por defecto | Descripción |
|-----------|-------|-------------------|-------------|
| Target | -30 a -6 dBFS | -18 dBFS | Nivel objetivo RMS |
| Gain | -24 a +24 dB | 0 dB | Ganancia aplicada manualmente |
| Threshold | -60 a -10 dB | -40 dB | Umbral para ignorar silencios |
| Ceiling | -6 a -1 dB | -3 dB | Protección contra picos excesivos |
| Meter Mode | 0-4 (VU, RMS, Peak, dBFS, Inf) | 0 (VU) | Tipo de medición |
| Auto Mode | 0/1 | 0 (Off) | Modo ganancia automática |
| Ride Mode | 0/1 | 0 (Off) | Corrección continua suave |
| Bypass | 0/1 | 0 (Off) | Desactiva procesamiento |

## Controles de la Interfaz

- **Perilla central**: Control manual de ganancia (-24 a +24 dB)
- **Perilla Target**: Establece el nivel objetivo (-30 a -6 dBFS)
- **Botón AUTO**: Activa/desactiva el modo automático
  - Inactivo: gris
  - Analizando: naranja intermitente
  - Completado: verde
- **Botón IN**: Activa/desactiva la corrección de ganancia (naranja cuando activo)
- **Botón RESET**: Restaura la ganancia a 0 dB
- **Botón BYPASS**: Desactiva el procesamiento sin detener la medición
- **Medidor LED vertical**: Muestra niveles de entrada y salida con zonas verde/amarilla/roja

## Requisitos del Sistema

- Windows 10/11 (64 bits)
- Visual Studio 2019 o 2022
- JUCE Framework (versión 7.x recomendada)
- FL Studio 26 (para pruebas)

## Instrucciones de Compilación

### 1. Configurar JUCE

Asegúrate de tener JUCE instalado y configurado en tu sistema. El plugin utiliza las siguientes funciones de JUCE:

- `juce::AudioProcessor` - Clase base del procesador
- `juce::AudioProcessorEditor` - Clase base del editor
- `juce::AudioProcessorValueTreeState` - Gestión de parámetros
- `juce::Decibels` - Conversión entre dB y lineal
- `juce::LookAndFeel_V4` - Personalización de la interfaz

### 2. Crear el Proyecto en Visual Studio

1. Abre Visual Studio
2. Crea un nuevo proyecto: "JUCE Plugin Project"
3. Selecciona el formato **VST3** para Windows 64 bits
4. Configura el identificador del plugin: `MLev` o similar
5. Añade todos los archivos `.h` y `.cpp` de la carpeta Source/

### 3. Configuración del Proyecto

En las propiedades del proyecto de Visual Studio:

- **Configuration Type**: Dynamic Library (.dll)
- **Platform Toolset**: v143 (Visual Studio 2022) o v142 (VS 2019)
- **Windows SDK Version**: 10.0 (latest)
- **Character Set**: Unicode

### 4. Compilar

1. Selecciona la configuración **Release** y plataforma **x64**
2. Compila el proyecto (Build > Build Solution)
3. El archivo VST3 resultante se generará en la carpeta de salida

### 5. Instalación

Copia el archivo `M-LEVEL.vst3` a:

```
C:\Program Files\Common Files\VST3
```

### 6. Uso en FL Studio 26

1. Abre FL Studio 26
2. Ve al mezclador (Channel Rack > Mixer)
3. Selecciona un slot de efecto en un canal
4. Elige "M-LEVEL" de la lista de plugins VST3
5. El plugin aparecerá con su interfaz personalizada

## Archivos Generados

- `M-LEVEL.vst3` - Plugin VST3 compilado
- `M-LEVEL.vst3\Contents\x86_64-win\M-LEVEL.vst3` - Binary del plugin

## Notas de Desarrollo

- El motor DSP evita asignaciones de memoria en `processBlock`
- El smoothing de ganancia previene clics y saltos de volumen
- Se protege contra valores NaN e infinitos en el procesamiento de audio
- La medición es independiente de la interfaz gráfica (no hay temporizadores de UI en el hilo de audio)
- Soporta procesamiento mono y estéreo
- Compatible con diferentes frecuencias de muestreo

## Licencia

Desarrollado por DJ MICHEL Audio Tools. Todos los derechos reservados.