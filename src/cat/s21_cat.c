#include "s21_cat.h"

#include <stdio.h>  // ввод вывод
#include <string.h>

// argv[] — массив аргументов командной строки
// argc-кол-во аргументов командной строки
// flags-структура которую мы определили
// f-указатель, функция-разбор флагов командной строки
void parse_flags(int argc, char *argv[], flags *f) {
  for (int i = 1; i < argc; i++) {  // i - номер текущего аргумента
    if (argv[i][0] == '-') {  // если аргумент начинается с '-'
      // j - номер символа в строке, массив строк(аргументов командной строки)
      for (int j = 1; argv[i][j] != '\0'; j++) {
        switch (argv[i][j]) {
          case 'b':
            // включаем флаг -b-нумеровать только непустые строки
            f->b = 1;
            break;
          case 'e':  // оказывать $ в конце строк и непечатаемые символы
            f->e = 1;
            break;
          case 'n':  // нумеровать все строки
            f->n = 1;
            break;
          case 's':  // сжимать пустые строки
            f->s = 1;
            break;
          case 't':  // показывать табуляции
            f->t = 1;
            break;
          default:
            break;
        }
      }
    }
  }
  if (f->b == 1) {
    f->n = 0;  // если включён -b, то отключаем -n
  }
}

void print_number(int line_num) {
  // %6d - число шириной 6 символов, \t - табуляция
  printf("%6d\t", line_num);
}

// flags-структура которую мы определили, f-указатель
void print_special_char(char c, flags *f) {
  if (f->t == 1 && c == '\t') {
    // ^I-способ показать невидимый символ табуляции в тексте
    printf("^I");
  } else if (f->e == 1 && c == '\t') {
    printf("^I");
    // Код символа c меньше 32 → значит,
    // c — управляющий (непечатаемый) символ
  } else if (f->e == 1 && c >= 0 && c < 32 && c != '\n' && c != '\t') {
    // ^-Обычный символ-печатается как есть
    // %c-Спецификатор формата-будет заменён на символ
    // c + 64-код символа (1+64)=A=65, b=66
    printf("^%c", c + 64);
  } else if (f->e == 1 && c == 127) {
    // ^? — специальное обозначение для символа DELETE
    printf("^?");
  } else {
    // "%c"-означает "вывести один символ", c-аргумент
    printf("%c", c);
  }
}

void print_line_end(flags *f) {
  if (f->e == 1) {
    // вывести символ $ и затем перейти на новую строку
    printf("$\n");
  } else {
    printf("\n");
  }
}

// Определяет, нужно ли выводить текущую строку при включённом флаге -s
// (сжатие пустых строк), Указатель на структуру с флагами
int should_print_line(int is_empty, int *prev_empty, flags *f) {
  int result = 1;  // по умолчанию выводим строку
  if (f->s == 1 && is_empty == 1) {  // строка пустая
    if (*prev_empty == 1) {  // если предыдущая строка ТОЖЕ пустая
      result = 0;
    } else {
      *prev_empty = 1;  // запоминаем, что эта строка пустая
    }
  } else {
    *prev_empty = 0;
  }
  return result;
}

// prev_empty-предыдущая пустая строка
// flags *f-Указатель на структуру с флагами
void process_line(char *line, int *line_num, int *prev_empty, flags *f) {
  int len = strlen(line);
  int is_empty = 0;

  if (len == 1 && line[0] == '\n') {
    is_empty = 1;  // строка пустая
  }

  if (len > 0 && line[len - 1] == '\n') {
    line[len - 1] = '\0';  // Замена \n на \0
    len--;
  }

  // is_empty-пуста ли текущая строка, f-структура с флагами
  int print_flag = should_print_line(is_empty, prev_empty, f);

  if (print_flag == 1) {
    // включен ли флаг n выключен b
    if (f->n == 1 && f->b == 0) {
      print_number(*line_num);
      *line_num = *line_num + 1;
    } else if (f->b == 1 && is_empty == 0) {
      print_number(*line_num);
      *line_num = *line_num + 1;
    }

    for (int i = 0; i < len; i++) {
      print_special_char(line[i], f);
    }

    print_line_end(f);
  }
}

// Указатель на структуру с флагами
void process_file(const char *filename, flags *f) {
  FILE *file = fopen(filename, "r");  // Режим-read (чтение)

  if (file == NULL) {
    // stderr-Вывод сообщения об ошибке в поток ошибок
    // %s-Спецификатор-подставляется имя файла
    fprintf(stderr, "s21_cat: %s: No such file or directory\n", filename);
    return;
  }

  char line[4096];
  int line_num = 1;
  int prev_empty = 0;  // prev_empty-предыдущая пустая строка

  while (fgets(line, sizeof(line), file) != NULL) {
    // f-Указатель на структуру с флагами
    process_line(line, &line_num, &prev_empty, f);
  }

  fclose(file);
}

int main(int argc, char *argv[]) {
  flags f;
  f.b = 0;  // обнуляем все флаги
  f.e = 0;
  f.n = 0;
  f.s = 0;
  f.t = 0;

  parse_flags(argc, argv, &f);

  for (int i = 1; i < argc; i++) {
    if (argv[i][0] != '-') {
      process_file(argv[i], &f);  // адрес переменной f в памяти
    }
  }

  return 0;
}