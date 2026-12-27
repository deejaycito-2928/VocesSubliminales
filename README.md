# Voces Subliminales - Deejaycito (VST3, C++/JUCE 8.0.4)

## Compilar en Windows 64 bits
1. Instala **Visual Studio 2022** (carga "Desarrollo para el escritorio con C++"), **CMake** y **Git**.
2. Descomprime en una ruta corta (p. ej. `C:\dev\Voces`) y ejecuta `compilar_windows.bat`.
   La primera vez descarga JUCE (necesita internet).

Sin Visual Studio: sube la carpeta a un repositorio de GitHub y ejecuta la acción **VST3 Windows**
(pestaña Actions). El `.vst3` queda como artefacto descargable.

## Instalar
Copia la carpeta `Voces Subliminales - Deejaycito.vst3` completa a
`C:\Program Files\Common Files\VST3\` y vuelve a escanear plugins en el DAW.

## Uso
- Nombres Reverb, Delay, Eco, Chorus, Flanger (punto cian): abren sus ajustes. Barra inferior: capas, integración, EQ, exportar.
- EQ: arrastrar = frecuencia/ganancia, rueda = Q, doble clic = activar, clic derecho = presets de EQ.
- Presets: clic en la estrella = favorito; clic derecho = renombrar, eliminar, exportar.
- Play = procesar, Stop = bypass, auriculares = escuchar en mono. El plugin no reproduce archivos.
- "Limitador actuando" indica que se ha contenido un pico (techo -0,3 dBFS de muestra, no true peak).

## Verificado (en Linux)
- Compila VST3 y Standalone; `Tests/Test.cpp`: 44,1/48/96 kHz, mono y estéreo, 39 presets sin superar el techo,
  bypass, estado, presets de usuario, cada parámetro altera el audio, 9 modos distintos.
- pluginval 1.0.3, nivel de rigor 8: superado.

## Pendiente de verificar
- Compilación en Windows y prueba en un DAW real (FL Studio, Reaper, Ableton...).
- Ajuste de oído de los presets con tu propia voz.

## Notas
- "Multicapa IA" es un modo DSP de capas; **no usa inteligencia artificial**.
- Con Balance extremo, inversión de fase o capas muy altas puede haber filtrado de peine: comprueba en mono.
- Los nombres de los presets son temáticos. El plugin transforma audio; no garantiza efectos mentales ni de salud.
- JUCE tiene licencia AGPLv3 / comercial: revisa https://juce.com antes de vender o distribuir el plugin.
