#ifndef MEMORY_H
#define MEMORY_H

typedef enum {
    EVENT_NONE = 0,
    EVENT_EXAM = 1,
    EVENT_BAD_GRADE = 2,
    EVENT_ANXIETY = 3,
    EVENT_TREATS = 4,
    EVENT_HOMESICK = 5,
    EVENT_HOBBY = 6,
} Event;

typedef enum {
    ACTION_NONE = 0,
    ACTION_ACT = 1,
    ACTION_AVOID = 2,
    ACTION_REST = 3
} Action;

typedef struct {
    Event event;
    Action action;
    int success;
} Experience;

typedef struct Memory Memory;

struct Memory {
    Experience *experiences;
    int count;
    int capacity;

    int (*add)(Memory *self, Event event, Action action, int success);
    int (*last_result)(const Memory *self, Event event, Action action);
    void (*print)(const Memory *self);
    void (*destroy)(Memory *self);
};

Memory *create_memory(void);
int memory_add(Memory *self, Event event, Action action, int success);
int memory_last_result(const Memory *self, Event event, Action action);
void memory_print(const Memory *self);
void memory_destroy(Memory *self);

const char *event_name(Event event);
const char *action_name(Action action);

#endif
