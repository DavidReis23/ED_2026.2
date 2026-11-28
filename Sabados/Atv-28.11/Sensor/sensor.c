#include <stdio.h>
#include <stdlib.h>
#include "sensor.h"

struct sensor {
    char identificador[20];
    char tipo[50];
    char unidade[20];
    float medicao;
};

Sensor sensor_cria(char *identificador, char *tipo, char *unidade) {

    Sensor s = malloc(sizeof(struct sensor));

    if (s == NULL) {
        return NULL;
    }

    snprintf(s->identificador, sizeof(s->identificador), "%s", identificador);
    snprintf(s->tipo, sizeof(s->tipo), "%s", tipo);
    snprintf(s->unidade, sizeof(s->unidade), "%s", unidade);

    s->medicao = 0.0;

    return s;
}

void sensor_registra(Sensor s, float medicao) {
    s->medicao = medicao;
}

void sensor_acessa(Sensor s) {
    printf("Identificador: %s\n", s->identificador);
    printf("Tipo: %s\n", s->tipo);
    printf("Unidade: %s\n", s->unidade);
    printf("Medicao: %.2f\n", s->medicao);
}

void sensor_libera(Sensor s) {
    free(s);
}