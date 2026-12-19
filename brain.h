#ifndef BRAIN_H
#define BRAIN_H
#include "emotion.h"
#include "memory.h"

typedef struct Brain Brain;

struct Brain {
    int energy;
    int stress;
    int concentration;
    Event current_event;
    Emotion *emotion;
    Memory *memory;

    void (*react)(Brain *self, Event event);
    Action (*think)(const Brain *self);
    void (*perform)(Brain *self, Action action);
    void (*rest)(Brain *self);
    void (*print)(const Brain *self);
    void (*destroy)(Brain *self);
};

Brain *create_brain(Emotion *emotion, Memory *memory);
void brain_react(Brain *self, Event event);
Action brain_think(const Brain *self);
void brain_perform(Brain *self, Action action);
void brain_rest(Brain *self);
void brain_print(const Brain *self);
void brain_destroy(Brain *self);

#endif
