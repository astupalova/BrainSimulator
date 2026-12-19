#ifndef EMOTION_H
#define EMOTION_H

typedef struct Emotion Emotion;

struct Emotion {
    const char *name;
    int intensity;
    int stress_effect;
    int energy_effect;
    int concentration_effect;

    void (*change)(Emotion *self, const char *name, int intensity,
                   int stress, int energy, int concentration);
    void (*print)(const Emotion *self);
    void (*destroy)(Emotion *self);
};

Emotion *create_emotion(void);
void emotion_change(Emotion *self, const char *name, int intensity,
                    int stress, int energy, int concentration);
void emotion_print(const Emotion *self);
void emotion_destroy(Emotion *self);

#endif
