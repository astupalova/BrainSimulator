#include "emotion.h"
#include <stdio.h>
#include <stdlib.h>

Emotion *create_emotion(void) {
    Emotion *self = malloc(sizeof(Emotion));
    if (self == NULL) return NULL;

    self->change = emotion_change;
    self->print = emotion_print;
    self->destroy = emotion_destroy;
    self->change(self, "Спокойствие", 30, 0, 0, 0);
    return self;
}

void emotion_change(Emotion *self, const char *name, int intensity, int stress, int energy, int concentration) {
    self->name = name;
    self->intensity = intensity;
    self->stress_effect = stress;
    self->energy_effect = energy;
    self->concentration_effect = concentration;
}

void emotion_print(const Emotion *self) {
    printf("Эмоция: %s (%d/100)\n", self->name, self->intensity);
}

void emotion_destroy(Emotion *self) {
    free(self);
}
