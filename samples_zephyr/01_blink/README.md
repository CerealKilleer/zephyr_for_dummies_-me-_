| Supported Targets | ESP32-S3 | RASPBERRY PI PICO 2 | STM32F103 - BLUE PILL |
| ----------------- | -------- | ------------------- | --------------------- |

# Blink Multi-Board — Zephyr RTOS

Ejemplo de blinky con dos LEDs (verde/rojo, alternando estado) usando GPIO
por Devicetree, portable entre distintas boards mediante overlays
independientes por placa. Sirve como referencia de la estructura mínima de
una app freestanding de Zephyr.

---

## Estructura del proyecto

```
.
├── boards/
│   ├── esp32s3_devkitc.overlay
│   ├── stm32f103.overlay
│   └── rpi_pico2.overlay
├── src/
│   └── main.c
├── CMakeLists.txt
└── prj.conf
```

### `CMakeLists.txt`
Define el punto de entrada del build: le dice a CMake dónde está el kernel
de Zephyr (`find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})`) y qué
archivos fuente componen la app (`target_sources`). Usa la variable de
entorno `ZEPHYR_BASE` en vez de una ruta fija — por eso este proyecto
compila igual sin importar en qué carpeta lo tengas, siempre que
`ZEPHYR_BASE` esté seteada (`export ZEPHYR_BASE=~/zephyrproject/zephyr`).

### `prj.conf`
Vacío en este ejemplo. Es el Kconfig común a todas las boards — aquí
irían opciones que necesitas sin importar en qué placa compiles (por
ejemplo `CONFIG_GPIO=y`, aunque en este caso ya viene activado por defecto
en ambas boards objetivo). Si algún día agregas algo que necesites en
*todas* las placas, va aquí; si es específico de una sola, va en su
`boards/<board>.conf`.

### `boards/<nombre-del-board-target>.overlay`
Devicetree overlay específico de cada placa — el mapeo entre "qué pin
físico" y "qué nombre lógico usa el código". West lo detecta y aplica
automáticamente por el nombre del archivo, sin flags adicionales.


### `src/main.c`
Lógica de la aplicación. Toma dos `gpio_dt_spec` vía `DT_ALIAS`, verifica
que el driver GPIO esté listo (`gpio_is_ready_dt`), configura ambos pines
como salida, y alterna su estado en un loop infinito con `k_msleep`.
Importante: el código no conoce ni le importa en qué pin físico está
cada LED — eso vive exclusivamente en el overlay de cada board. Es el mismo
principio de separación hardware/lógica que reforzamos en la guía general.

---

## ESP32S3 DevKitC

### Qué hace el overlay

```dts
aliases {
    my-led-green = &led0;
    my-led-red = &led1;
};
leds {
    compatible = "gpio-leds";
    led0: d13 { gpios = <&gpio0 13 GPIO_ACTIVE_HIGH>; };
    led1: d48 { gpios = <&gpio1 48 GPIO_ACTIVE_HIGH>; };
};
```

Define dos nodos GPIO-LED (`d13` en GPIO0 pin 13, `d48` en GPIO1 pin 48) y
los expone como los alias `my-led-green`/`my-led-red`, que es justo lo que
`main.c` busca vía `DT_ALIAS(my_led_green)` / `DT_ALIAS(my_led_red)` — los
guiones del alias se traducen a guiones bajos automáticamente en la macro
generada, por eso `my-led-green` en el `.overlay` se lee como
`my_led_green` en C.


### Comandos

```bash
export ZEPHYR_BASE=~/zephyrproject/zephyr

west build -p always -b esp32s3_devkitc/esp32s3/procpu -- -DDTC_FILE=boards/esp32s3_devkitc.overlay

west flash

west espressif monitor
```

---

## RPi Pico2 (RP2350)


### Comandos

```bash
export ZEPHYR_BASE=~/zephyrproject/zephyr

west build -p always -b rpi_pico2/rp2350a/m33 -DDTC_FILE=boards/rpi_pico2.overlay

west flash   # requiere picotool, o copia el .uf2 manualmente en modo BOOTSEL

picocom -b 115200 /dev/ttyACM0   # o /dev/ttyUSB0 si usas consola por UART físico
```

## BLUE PILL (STM32F103_DEV)

Para usar el stm32 se requiere de la herramienta stm32flash, la cual en arch se puede descargar desde el AUR

### Comandos

```bash
export ZEPHYR_BASE=~/zephyrproject/zephyr

west build -p always -b stm32_min_dev -- -DDTC_OVERLAY_FILE=boards/stm32f103.overlay

stm32flash -w build/zephyr/zephyr.bin -v -g 0x0 /dev/ttyUSB0
```


---

## Cheatsheet rápido

```bash
# Limpiar build
rm -rf build

# ESP32S3 DevKitC
west build -p always -b esp32s3_devkitc/esp32s3/procpu . && west flash && west espressif monitor

# RPi Pico2
west build -p always -b rpi_pico2/rp2350a/m33 . && west flash
```