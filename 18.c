#include <stdio.h>
#include <locale.h>

// Прототипы функций
void z1_points(float x1, float y1, char n1, float x2, float y2, char n2);
void put_point(float x, float y, char name);
float dist(float x1, float y1, float x2, float y2);
void point_quarter(float x, float y, char name);

void z2_time(int hour, int min, int sec, int mday, int mon, int year, int wday, int yday);
void z2_3_center(char msg[]);

void z3_employees(int count);

int main() {
    setlocale(LC_ALL, "Russian");

    int choice;

    do {
        printf("\n1 - Задание 1 (точки)\n");
        printf("2 - Задание 2 и 2.2 (время и даты)\n");
        printf("3 - Задание 2.3 (центрирование и окно)\n");
        printf("4 - Задание 3, вариант 6 (сотрудники, май)\n");
        printf("0 - Выход\n");
        printf("Выбор: ");

        if (scanf("%d", &choice) != 1) {
            break;
        }

        switch (choice) {
            case 1:
                z1_points(1.0f, 2.0f, 'A', 5.0f, -3.0f, 'B');
                break;
            case 2:
                // Текущие значения времени и даты (ч, м, с, день, мес 1..12, год, день нед 0..6, день года 1..366)
                z2_time(20, 18, 0, 13, 12, 2026, 0, 347);
                break;
            case 3: {
                char msg[81];
                printf("Введите сообщение: ");
                scanf(" %60[^\n]", msg);
                z2_3_center(msg);
                break;
            }
            case 4:
                z3_employees(5);
                break;
            case 0:
                printf("Выход\n");
                break;
            default:
                printf("Неверный выбор\n");
                break;
        }
    } while (choice != 0);

    return 0;
}

void z1_points(float x1, float y1, char n1, float x2, float y2, char n2) {
    float ux, uy, uname;
    float vx, vy, vname;
    float mx, my;

    printf("Точка 1: ");
    put_point(x1, y1, n1);
    printf("\n");

    printf("Точка 2: ");
    put_point(x2, y2, n2);
    printf("\n");

    printf("Расстояние: %.2f\n", dist(x1, y1, x2, y2));

    printf("Введите имя (1 символ) и координаты x, y первой точки: ");
    scanf(" %c %f %f", &uname, &ux, &uy);

    printf("Введите имя (1 символ) и координаты x, y второй точки: ");
    scanf(" %c %f %f", &vname, &vx, &vy);

    // Середина отрезка между двумя введёнными точками
    mx = (ux + vx) / 2.0f;
    my = (uy + vy) / 2.0f;
    printf("Середина отрезка: ");
    put_point(mx, my, 'M');
    printf("\n");

    point_quarter(ux, uy, uname);
    point_quarter(vx, vy, vname);
}

void put_point(float x, float y, char name) {
    printf("point %c (%.1f, %.1f)", name, x, y);
}

float dist(float x1, float y1, float x2, float y2) {
    float dx = x2 - x1;
    float dy = y2 - y1;
    float s = dx * dx + dy * dy;
    float r = 0.0f;

    // Подбор корня без math.h
    while (r * r < s) {
        r = r + 0.001f;
    }
    return r;
}

void point_quarter(float x, float y, char name) {
    if (x > 0.0f && y > 0.0f) {
        printf("Точка %c в I четверти\n", name);
    } else if (x < 0.0f && y > 0.0f) {
        printf("Точка %c во II четверти\n", name);
    } else if (x < 0.0f && y < 0.0f) {
        printf("Точка %c в III четверти\n", name);
    } else if (x > 0.0f && y < 0.0f) {
        printf("Точка %c в IV четверти\n", name);
    } else {
        printf("Точка %c на оси или в начале координат\n", name);
    }
}

void z2_time(int hour, int min, int sec, int mday, int mon, int year, int wday, int yday) {
    char *days[7] = {
        "воскресенье", "понедельник", "вторник",
        "среда", "четверг", "пятница", "суббота"
    };
    char *months[12] = {
        "января", "февраля", "марта", "апреля", "мая", "июня",
        "июля", "августа", "сентября", "октября", "ноября", "декабря"
    };
    char *roman[12] = {
        "I", "II", "III", "IV", "V", "VI",
        "VII", "VIII", "IX", "X", "XI", "XII"
    };
    int days_in_month[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int total_days, d_sun, h_sun, cur_min, start_min, end_min, rem_sec;
    char *season;

    if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)) {
        days_in_month[1] = 29;
        total_days = 366;
    } else {
        total_days = 365;
    }

    printf("Время: %02d:%02d:%02d\n", hour, min, sec);

    // 1. День недели словами
    printf("1. День недели: %s\n", days[wday]);

    // 2. День, месяц и год через разделитель
    printf("2. Дата: %02d.%02d.%04d\n", mday, mon, year);

    // 3. День (цифра) и месяц (слово)
    printf("3. Дата: %d %s\n", mday, months[mon - 1]);

    // 4. Сегодня N-й день k года
    printf("4. сегодня %d-й день %d года\n", yday, year);

    // 5. До воскресенья k дней и m часов
    d_sun = (7 - wday) % 7;
    if (d_sun == 0 && (hour > 0 || min > 0 || sec > 0)) {
        d_sun = 7;
    }
    h_sun = d_sun * 24 - hour;
    if (h_sun < 0) {
        h_sun = 0;
    }
    printf("5. до воскресенья %d дней и %d часов\n", d_sun, h_sun);

    // 6. С первой пары (08:00) прошло k часов m минут
    cur_min = hour * 60 + min;
    start_min = 8 * 60;
    if (cur_min >= start_min) {
        printf("6. с первой пары прошло %d часов %d минут\n",
               (cur_min - start_min) / 60, (cur_min - start_min) % 60);
    } else {
        printf("6. первая пара ещё не началась\n");
    }

    // 7. До Нового года осталось m месяцев и k дней
    printf("7. до Нового года осталось %d месяцев и %d дней\n",
           12 - mon, total_days - yday);

    // 8. До конца пары (95 мин с 08:00 -> 09:35) m минут и s секунд
    end_min = start_min + 95;
    if (cur_min < end_min || (cur_min == end_min && sec == 0)) {
        rem_sec = (end_min - cur_min) * 60 - sec;
        if (rem_sec < 0) {
            rem_sec = 0;
        }
        printf("8. до конца пары %d минут и %d секунд\n", rem_sec / 60, rem_sec % 60);
    } else {
        printf("8. первая пара уже закончилась\n");
    }

    // 9. До конца месяца d дней, до конца года m месяцев
    printf("9. до конца месяца %d дней, до конца года %d месяцев\n",
           days_in_month[mon - 1] - mday, 12 - mon);

    // 10. Месяц (римская цифра) и год (число)
    printf("10. Месяц и год: %s %d\n", roman[mon - 1], year);

    // 11. Время года и две последние цифры года
    if (mon == 12 || mon == 1 || mon == 2) {
        season = "Зима";
    } else if (mon >= 3 && mon <= 5) {
        season = "Весна";
    } else if (mon >= 6 && mon <= 8) {
        season = "Лето";
    } else {
        season = "Осень";
    }
    printf("11. %s, год: %02d\n", season, year % 100);
}

void z2_3_center(char msg[]) {
    char line[82];
    int len = 0;
    int left, right, i, box_left;

    while (msg[len] != '\0') {
        len++;
    }
    if (len > 80) {
        len = 80;
    }

    left = (80 - len) / 2;
    right = 80 - len - left;

    // Заполняем строку шириной 80 символов с '*' по краям
    for (i = 0; i < left; i++) {
        line[i] = '*';
    }
    for (i = 0; i < len; i++) {
        line[left + i] = msg[i];
    }
    for (i = 0; i < right; i++) {
        line[left + len + i] = '*';
    }
    line[80] = '\0';

    sprintf(line, "%s", line);
    printf("\n%s\n\n", line);

    // Окно шириной 10 символов по центру строки 80 символов
    box_left = (80 - 10) / 2;
    for (i = 0; i < box_left; i++) {
        printf(" ");
    }
    printf("+--------+\n");

    for (i = 0; i < box_left; i++) {
        printf(" ");
    }
    printf("|  ОКНО  |\n");

    for (i = 0; i < box_left; i++) {
        printf(" ");
    }
    printf("+--------+\n");
}

void z3_employees(int count) {
    char surname[10][50];
    char name[10][50];
    char patronymic[10][50];
    char position[10][50];
    float salary[10];
    int day[10];
    int month[10];
    int year[10];
    int i, found = 0;

    if (count > 10) {
        count = 10;
    }

    printf("Введите данные о %d сотрудниках:\n", count);
    for (i = 0; i < count; i++) {
        printf("\nСотрудник %d:\n", i + 1);
        printf("Фамилия: ");
        scanf("%49s", surname[i]);
        printf("Имя: ");
        scanf("%49s", name[i]);
        printf("Отчество: ");
        scanf("%49s", patronymic[i]);
        printf("Должность: ");
        scanf("%49s", position[i]);
        printf("Зарплата: ");
        scanf("%f", &salary[i]);
        printf("Дата рождения (день месяц год): ");
        scanf("%d %d %d", &day[i], &month[i], &year[i]);
    }

    printf("\nСотрудники, родившиеся в мае:\n");
    for (i = 0; i < count; i++) {
        if (month[i] == 5) {
            printf("%s %s %s | %s | %.2f | %02d.%02d.%04d\n",
                   surname[i], name[i], patronymic[i],
                   position[i], salary[i],
                   day[i], month[i], year[i]);
            found = 1;
        }
    }

    if (found == 0) {
        printf("Таких сотрудников нет\n");
    }
}
