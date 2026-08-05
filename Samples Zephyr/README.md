# EJEMPLOS BASICOS DE USO ZEPHYR

En este directorio se encuentra los ejemplos basicos de uso de Zephyr, así como comandos basicos y la guia simplificada para su instalación

## Requerimientos

- Zephyr SDK v1.0.1
- west v1.5.0
- MCU

## INSTALACIÓN

### Instale las dependencias 

Arch Linux:

```bash
sudo pacman -Syu --needed git cmake ninja gperf ccache dfu-util dtc wget python python-pip python-setuptools python-wheel base-devel file
```
Ubuntu/debian

```bash
sudo apt update

sudo apt install --no-install-recommends git cmake ninja-build gperf ccache dfu-util device-tree-compiler wget python3-dev python3-pip python3-setuptools python3-venv python3-wheel build-essential file
```

### Entorno virtual, west y workspace

Use un entorno virtual para la instalación de west
```bash
#1. Cree el directorio 
mkdir -p ~/zephyrproject && cd ~/zephyrproject

#2. Cree e inicie el entrono virtual
python -m venv .[venv]

source .[venv]/bin/activate

#3. Instale west
pip install west
```
Luego de tener el entorno virtual e instalar west inicialice la herramienta y actualicela

```bash
west init . 

west update

pip install -r zephyr/scripts/requirements.txt

west zephyr-export
```

### SDK

Instale el SDK y los toolchains mediante:

```bash
cd ~

wget https://github.com/zephyrproject-rtos/sdk-ng/releases/latest/download/zephyr-sdk-<version>_linux-x86_64.tar.xz

tar xf zephyr-sdk-<version>_linux-x86_64.tar.xz

cd zephyr-sdk-<version>

./setup.sh

``` 
Revise la [página de releases](https://github.com/zephyrproject-rtos/sdk-ng/releases) para la versión exacta. setup.sh te preguntará si quieres instalar udev rules para debuggers — acepta, te sirven para JTAG más adelante.

Siempre que quiera usar el zephyr en una aplicación fuera del directorio de `zephyrproject` use el siguiente comando:

```bash
export ZEPHYR_BASE=~/zephyrproject/zephyr
```

## COMANDOS DE COMPILACIÓN Y USO

Para compilar una aplicación:

```bash
west -p always -b [board] 
```

Si se realiza con un `overlay` use las banderas:

```bash
west -p always -b [board] -- -DDTC_OVERLAY_FILE=boards/[nombre_del_archivo].overlay
```

Y en caso de usar un archivo de configuración `prj.conf` use:

```bash
west -p always -b [board] -- -DCONF_FILE=prj.conf
```

En ocasiones, por modularidad, en la carpeta `boards` encontrara un archivo de configuración `[board].conf` para compilar con este archivo, lo cual será lo deseable la mayoria de veces que este archivo este presente use:

```bash
west -p always -b [board] -- -DEXTRA_CONF_FILE=boards/[nombre_del_archivo].conf
```

Para ver las [board] disponible dirijase al apartado de placas disponible en la [documentación de zephyr](https://docs.zephyrproject.org/latest/boards/index.html#)

Para flahsear el mcu que este usando utilice:

```bash
west flash
``` 

Si usa el `esp32s3` podrá ver la salida del monitor serial mediante

```bash
west flash && west espressif monitor
```
Para el caso de la `rpi_pico`:

```bash
west flash && picocom -b 115200 /dev/ttyACM0
``` 

> Debe contar con el picotool para eso: `sudo pacman -S picotool` ó `sudo apt install picotool` 


## LISTA DE EJEMPLOS (Por ahora)

1. **01_Blink:** Blink de un led usando el DTC.
2. **02_Cmake_demo:** Ejemplo demostrativo de como usar el cmake para crear librerias, imprime un mensaje en terminal y controla un led, también usa DTC.
3. **03_kconfig_demo:** Ejemplo demostrativo de como usar el `menuconfig` para habilitar modulo de software, ademas, muestra como crear un modulo propio y configurarlo para su uso. 


