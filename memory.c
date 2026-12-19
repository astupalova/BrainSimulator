#include "memory.h"
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <stdint.h>

Memory *create_memory(void) {
    Memory *self = malloc(sizeof(Memory));
    if (self == NULL) return NULL;

    self->count = 0;
    self->capacity = 6;
    self->experiences = malloc(self->capacity * sizeof(Experience));
    if (self->experiences == NULL) {
        free(self);
        return NULL;
    }

    self->add = memory_add;
    self->last_result = memory_last_result;
    self->print = memory_print;
    self->destroy = memory_destroy;
    return self;
}

int memory_add(Memory *self, Event event, Action action, int success) {
    if (self->count == self->capacity) {
        if (self->capacity > INT_MAX / 2) return 0;
        int new_capacity = self->capacity * 2;
        if ((size_t)new_capacity > SIZE_MAX / sizeof(Experience)) return 0;

        Experience *temp = realloc(self->experiences,
                                   new_capacity * sizeof(Experience));
        if (temp == NULL) return 0;

        self->experiences = temp;
        self->capacity = new_capacity;
    }

    self->experiences[self->count].event = event;
    self->experiences[self->count].action = action;
    self->experiences[self->count].success = success;
    self->count++;
    return 1;
}

int memory_last_result(const Memory *self, Event event, Action action) {
    for (int i = self->count - 1; i >= 0; i--) {
        if (self->experiences[i].event == event &&
            self->experiences[i].action == action) {
            return self->experiences[i].success;
        }
    }
    return -1;
}

void memory_print(const Memory *self) {
    printf("\nВоспоминания: %d (вместимость: %d)\n", self->count, self->capacity);
    for (int i = 0; i < self->count; i++) {
        printf("%d. %s | %s | %s\n", i + 1,
               event_name(self->experiences[i].event),
               action_name(self->experiences[i].action),
               self->experiences[i].success ? "Успех" : "Ошибка");
    }
}

void memory_destroy(Memory *self) {
    free(self->experiences);
    free(self);
}

const char *event_name(Event event) {
    switch (event) {
        case EVENT_EXAM: return "Завтра экзамен";
        case EVENT_BAD_GRADE: return "Плохая оценка";
        case EVENT_ANXIETY: return "Тревога из-за нагрузки по учебе";
        case EVENT_TREATS: return "Покушал вкусностей";
        case EVENT_HOMESICK: return "Тоска по дому";
        case EVENT_HOBBY: return "Нашел новое хобби";
        default: return "Нет события";
    }
}

const char *action_name(Action action) {
    switch (action) {
        case ACTION_ACT: return "Разобраться с ситуацией";
        case ACTION_AVOID: return "Избегать ситуации";
        case ACTION_REST: return "Сделать паузу и вернуться к ситуации";
        default: return "Нет действия";
    }
}
