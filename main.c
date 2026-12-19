#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "brain.h"
#include "emotion.h"
#include "memory.h"

static int read_choice(int max) {
    char line[128];
    int choice;
    char extra;
    while (1) {
        printf("Ваш выбор: ");
        if (fgets(line, sizeof(line), stdin) == NULL) return 0;
        if (strchr(line, '\n') == NULL && !feof(stdin)) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {}
            printf("Слишком длинный ввод.\n");
            continue;
        }
        if (sscanf(line, "%1d %c", &choice, &extra) == 1 &&
            choice >= 0 && choice <= max) return choice;
        printf("Введите число от 0 до %d.\n", max);
    }
}

int main(void) {
    system("chcp 65001");
    Emotion *emotion = create_emotion();
    Memory *memory = create_memory();
    Brain *brain = create_brain(emotion, memory);
    if (brain == NULL) {
        printf("Ошибка создания объектов.\n");
        if (emotion != NULL) emotion->destroy(emotion);
        if (memory != NULL) memory->destroy(memory);
        return 1;
    }

    printf("========== Симулятор Мозга Первокурсника ВШЭ ==========\n");
    brain->print(brain);

    int choice;
    do {
        printf("\n1. Жизненное событие\n"
               "2. Разрешить ситуацию\n"
               "3. Посмотреть воспоминания\n"
               "4. Обдумать ситуацию\n"
               "5. Отдохнуть\n"
               "6. Состояние мозга\n"
               "0. Выход из симулятора\n");
        choice = read_choice(6);

        switch (choice) {
            case 1: {
                printf("\n1. Скоро сессия, надо готовиться...\n"
                       "2. Получил оценку ниже 4\n"
                       "3. Тревога из-за нагрузки по учебе\n"
                       "4. Покушал вкусностей\n"
                       "5. Тоска по дому\n"
                       "6. Нашел новое хобби\n"
                       "0. Назад\n");
                int event = read_choice(6);
                if (event != 0) brain->react(brain, (Event)event);
                break;
            }
            case 2: {
                printf("\n1. Разобраться с ситуацией\n"
                       "2. Избегать ситуации\n"
                       "3. Сделать паузу и вернуться к ситуации\n"
                       "0. Назад\n");
                int action = read_choice(3);
                if (action != 0) brain->perform(brain, (Action)action);
                break;
            }
            case 3:
                memory->print(memory);
                break;
            case 4:
                brain->think(brain);
                break;
            case 5:
                brain->rest(brain);
                break;
            case 6:
                brain->print(brain);
                break;
        }
    } while (choice != 0);

    brain->destroy(brain);
    emotion->destroy(emotion);
    memory->destroy(memory);
    printf("Симуляция завершена.\n");
    return 0;
}
