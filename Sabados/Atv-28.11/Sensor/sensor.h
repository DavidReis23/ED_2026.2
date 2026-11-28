#ifndef SENSOR_H
#define SENSOR_H

typedef struct sensor *Sensor;

Sensor sensor_cria(char *identificador, char *tipo, char *unidade);

void sensor_registra(Sensor s, float medicao);

void sensor_acessa(Sensor s);

void sensor_libera(Sensor s);

#endif