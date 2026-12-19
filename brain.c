#include "brain.h"
#include <stdio.h>
#include <stdlib.h>

static int clamp(int value) {
    if (value < 0) return 0;
    if (value > 100) return 100;
    return value;
}

static void update_state(Brain *self, int stress, int energy, int concentration) {
    self->stress = clamp(self->stress + stress);
    self->energy = clamp(self->energy + energy);
    self->concentration = clamp(self->concentration + concentration);
}

Brain *create_brain(Emotion *emotion, Memory *memory) {
    if (emotion == NULL || memory == NULL) return NULL;
    Brain *self = malloc(sizeof(Brain));
    if (self == NULL) return NULL;

    self->energy = 80;
    self->stress = 35;
    self->concentration = 70;
    self->current_event = EVENT_NONE;
    self->emotion = emotion;
    self->memory = memory;

    self->react = brain_react;
    self->think = brain_think;
    self->perform = brain_perform;
    self->rest = brain_rest;
    self->print = brain_print;
    self->destroy = brain_destroy;
    return self;
}

void brain_react(Brain *self, Event event) {
    if (self->current_event != EVENT_NONE) {
        printf("Сначала выберите действие для текущей ситуации.\n");
        return;
    }

    Emotion *e = self->emotion;
    switch (event) {
        case EVENT_EXAM:
            e->change(e, "Страх", 75, 25, -15, -10);
            break;
        case EVENT_BAD_GRADE:
            e->change(e, "Грусть", 70, 20, -10, -15);
            break;
        case EVENT_ANXIETY:
            e->change(e, "Тревога", 80, 25, -20, -10);
            break;
        case EVENT_TREATS:
            e->change(e, "Радость", 65, -15, 15, 20);
            break;
        case EVENT_HOMESICK:
            e->change(e, "Тоска", 80, 10, -20, -25);
            break;
        case EVENT_HOBBY:
            e->change(e, "Вдохновение", 60, -30, 10, 5);
            break;
        default:
            return;
    }

    self->current_event = event;
    update_state(self, e->stress_effect, e->energy_effect,
                 e->concentration_effect);
    printf("\nСобытие: %s\n", event_name(event));
    self->print(self);
}

static void print_distortion(Event event) {
    switch (event) {
        case EVENT_EXAM:
            printf("Искажение: катастрофизация. Я точно завалю матан :_(\n");
            break;
        case EVENT_BAD_GRADE:
            printf("Искажение: сверхобобщение. Смерть в нищите уже рядом :(\n");
            break;
        case EVENT_ANXIETY:
            printf("Искажение: преувеличение. Я вечно ничего не успеваю!\n");
            break;
        case EVENT_TREATS:
            printf("Искажение: чувство вины. Я обжираюсь и ничего не делаю!\n");
            break;
        case EVENT_HOMESICK:
            printf("Искажение: отчужденнность. Я здесь чужой, меня тут никто не понимает :(\n");
            break;
        case EVENT_HOBBY:
            printf("Искажение: эскапизм. Я мастер на все руки! Нафиг мне вышка :)\n");
            break;
        default:
            break;
    }
}

Action brain_think(const Brain *self) {
    if (self->current_event == EVENT_NONE) {
        printf("Сначала выберите событие.\n");
        return ACTION_NONE;
    }

    int high_stress = self->stress >= 60;
    int need_rest = high_stress || self->energy < 30;
    Action preferred = need_rest ? ACTION_REST : ACTION_ACT;
    Action impulse = preferred;
    if (high_stress && self->emotion->intensity >= 60) {
        print_distortion(self->current_event);
        impulse = ACTION_AVOID;
    } else {
        printf("Когнитивное искажение не сработало.\n");
    }

    printf("Первая мысль: %s\n", action_name(impulse));
    Memory *m = self->memory;
    int previous = m->last_result(m, self->current_event, impulse);
    Action suggestion = impulse;

    if (previous == 0) {
        printf("Память: Не наступай на те же грабли пж.\n");
        suggestion = preferred;
        if (suggestion == impulse) {
            if (impulse == ACTION_ACT) suggestion = ACTION_REST;
            else suggestion = ACTION_ACT;
        }
        if (m->last_result(m, self->current_event, suggestion) == 0) {
            printf("Память: похожее не помогло раньше.\n");
            suggestion = preferred;
            printf("Выбор сделан по текущему состоянию.\n");
        } else {
            printf("Мозг пересматривает первую мысль.\n");
        }
    } else if (previous == 1) {
        printf("Память: Похожее раньше помогало.\n");
    } else if (impulse != preferred &&
               m->last_result(m, self->current_event, preferred) == 1) {
        printf("Память: У меня есть более подходящая мысль.\n");
        suggestion = preferred;
    } else {
        printf("Память: Я впервые с таким сталкиваюсь.\n");
    }

    printf("Предложение симулятора: %s\n", action_name(suggestion));
    return suggestion;
}

void brain_perform(Brain *self, Action action) {
    if (self->current_event == EVENT_NONE) {
        printf("Сначала выберите Жизненное событие.\n");
        return;
    }
    if (action < ACTION_ACT || action > ACTION_REST) return;

    int success;
    if (action == ACTION_AVOID) {
        success = 0;
    } else if (action == ACTION_ACT) {
        success = self->stress < 60 && self->energy >= 30;
    } else {
        success = self->stress >= 60 || self->energy < 30;
    }

    if (!self->memory->add(self->memory, self->current_event, action, success)) {
        printf("Не удалось выделить память. Действие не выполнено.\n");
        return;
    }

    printf("\nВыбранное действие: %s\n", action_name(action));
    if (action == ACTION_AVOID) {
        update_state(self, 10, -5, -5);
        printf("Проблема осталась нерешенной, стресс вырос.\n");
    } else if (action == ACTION_ACT) {
        if (success) {
            update_state(self, -15, -10, 10);
            printf("Удалось конструктивно отреагировать на ситуацию.\n");
        } else {
            update_state(self, 10, -15, -10);
            printf("В текущем состоянии не удалось эффективно действовать.\n");
        }
    } else {
        update_state(self, -30, 20, 10);
        if (success) printf("Пауза помогла восстановить ресурсы.\n");
        else printf("Пауза улучшила состояние, но не решила текущую задачу.\n");
    }

    Emotion *e = self->emotion;
    if (success) e->change(e, "Уверенность", 50, 0, 0, 0);
    else e->change(e, "Разочарование", 60, 0, 0, 0);

    printf("Результат сохранен в памяти: %s.\n", success ? "успех" : "ошибка");
    self->current_event = EVENT_NONE;
    self->print(self);
}

void brain_rest(Brain *self) {
    if (self->current_event != EVENT_NONE) {
        printf("Для текущей ситуации выберите действие через пункт 2.\n");
        return;
    }
    update_state(self, -20, 25, 15);
    Emotion *e = self->emotion;
    e->change(e, "Спокойствие", 30, 0, 0, 0);
    printf("Мозг отдохнул.\n");
    self->print(self);
}

void brain_print(const Brain *self) {
    printf("Энергия: %d/100\n", self->energy);
    printf("Стресс: %d/100\n", self->stress);
    printf("Концентрация: %d/100\n", self->concentration);
    self->emotion->print(self->emotion);
    printf("Текущая ситуация: %s\n", event_name(self->current_event));
}

void brain_destroy(Brain *self) {
    free(self);
}