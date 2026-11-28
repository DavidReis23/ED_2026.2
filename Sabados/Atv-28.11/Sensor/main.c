#include <stdio.h>
#include "sensor.h"

int main(void) {

    Sensor s = sensor_cria("S001", "Temperatura", "Celsius");

    if (s == NULL) {
        return 1;
    }

    sensor_registra(s, 32.5);

    sensor_acessa(s);

    sensor_libera(s);

    return 0;
}