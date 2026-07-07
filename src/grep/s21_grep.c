#include "s21_grep.h"

// Поиск текста по шаблону (например, найти все строки,
// содержащие "Hello")
// в моём коде для например regfree() — освобождает память
#include <regex.h>
#include <stdio.h>
#include <stdlib.h>  // для работы с памятью free освобождение
#include <string.h>

// инициализация всех флагов в 0
void init_flags(flags *f) {
  f->i = 0;  // выключаем все флаги
  f->e = 0;
  f->v = 0;
  f->c = 0;
  f->l = 0;
  f->n = 0;
  f->h = 0;
  f->s = 0;
  f->f = 0;
  f->o = 0;
}

// добавление шаблона в массив
void add_pattern(char *patterns[], int *patterns_count, const char *pattern) {
  // malloc-выделение памяти (Memory Allocation).
  // Выделяет кусок памяти в куче (heap) и возвращает указатель
  // на начало этого куска
  patterns[*patterns_count] = malloc(strlen(pattern) + 1);
  // выделение памяти, 1 для \0-конец строки
  // Копирует содержимое pattern в массив patterns[patterns_count]
  // string copy-функция для копирования строки из одного места в другое
  strcpy(patterns[*patterns_count], pattern);
  *patterns_count = *patterns_count + 1;
}

// загрузка шаблонов из файла (флаг -f)
void load_patterns_from_file(char *patterns[], int *patterns_count,
                             const char *filename) {
  FILE *file = fopen(filename, "r");
  if (file != NULL) {
    char pattern_line[4096];
    while (fgets(pattern_line, sizeof(pattern_line), file) != NULL) {
      int len = strlen(pattern_line);
      if (len > 0 && pattern_line[len - 1] == '\n') {  // перевод строки
        pattern_line[len - 1] = '\0';
      }
      add_pattern(patterns, patterns_count, pattern_line);
    }
    fclose(file);
  }
}

// проверка совпадения с одним шаблоном
// параметр для игнорирования регистра
int match_single_pattern(const char *line, const char *pattern,
                         int ignore_case) {
  // Тип для хранения скомпилированного регулярного выражения
  regex_t regex;
  // Флаг — использовать расширенный синтаксис регулярных выражений
  int cflags = REG_EXTENDED;
  int result = 0;

  if (ignore_case == 1) {
    // если флаг -i включен то добавляем флаг
    // reg_icase-регистронезависимый поиск к флагам
    // REG_ICASE-игнорировать регистр
    cflags = cflags | REG_ICASE;
  }

  // regcomp-функция компиляции регулярного выражения
  if (regcomp(&regex, pattern, cflags) == 0) {
    // regexec-функция поиск совпадения с регулярным выражением
    if (regexec(&regex, line, 0, NULL, 0) == 0) {
      result = 1;
    }
    // Освобождает память удаляет скомпилированное regex
    regfree(&regex);
  }

  return result;
}

// проверка совпадения со всеми шаблонами
// игнорировать регистр
int match_pattern(const char *line, char *patterns[], int patterns_count,
                  int ignore_case) {
  int result = 0;

  for (int p = 0; p < patterns_count; p++) {
    if (match_single_pattern(line, patterns[p], ignore_case) == 1) {
      result = 1;
      p = patterns_count;  // выход из цикла (замена break)
    }
  }

  return result;
}

// вывод только совпавшей части строки (флаг -o)
// параметр для игнорирования регистра
void print_matching_part(const char *line, char *patterns[], int patterns_count,
                         int ignore_case) {
  for (int p = 0; p < patterns_count; p++) {
    // Тип для хранения скомпилированного регулярного выражения
    regex_t regex;
    // Константа-использовать расширенный синтаксис регулярных выражений
    int cflags = REG_EXTENDED;

    if (ignore_case == 1) {
      // если флаг -i включен то добавляем флаг
      // reg_icase-регистронезависимый поиск к флагам
      // REG_ICASE-игнорировать регистр
      cflags = cflags | REG_ICASE;
    }

    if (regcomp(&regex, patterns[p], cflags) == 0) {
      // regmatch_t-Тип данных-структура для хранения позиций совпадения
      // стандартный тип из библиотеки <regex.h>
      regmatch_t match;
      const char *ptr = line;

      while (regexec(&regex, ptr, 1, &match, 0) == 0) {
        // rm_so и rm_eo-поля структуры хранят индексы начала и конца
        // найденного совпадения в строке
        for (int i = match.rm_so; i < match.rm_eo; i++) {
          printf("%c", ptr[i]);  // Выводит один символ на экран.
        }
        printf("\n");
        // Сдвигаем указатель на длину совпадения, чтобы найти следующее
        ptr = ptr + match.rm_eo;
      }
      // Освобождает память, выделенную под регулярное выражение.
      regfree(&regex);
    }
  }
}

// вывод совпавшей строки (с учётом флагов -h, -n, -o)
void print_match(const char *filename, int line_num, const char *line, flags *f,
                 char *patterns[], int patterns_count, int file_count) {
  if (f->l == 1) {
    printf("%s\n", filename);
    return;
  }
  if (file_count > 1 && f->h == 0) {
    printf("%s:", filename);
  }

  if (f->n == 1) {
    printf("%d:", line_num);
  }

  if (f->o == 1) {
    print_matching_part(line, patterns, patterns_count, f->i);
  } else {
    printf("%s\n", line);
  }
}

// проверка, является ли символ допустимым флагом
int is_valid_flag(char c) {
  return (c == 'i' || c == 'v' || c == 'c' || c == 'l' || c == 'n' ||
          c == 'h' || c == 's' || c == 'o');
}

// установка флага в структуру
void set_flag(char c, flags *f) {
  switch (c) {
    case 'i':
      f->i = 1;
      break;
    case 'v':
      f->v = 1;
      break;
    case 'c':
      f->c = 1;
      break;
    case 'l':
      f->l = 1;
      break;
    case 'n':
      f->n = 1;
      break;
    case 'h':
      f->h = 1;
      break;
    case 's':
      f->s = 1;
      break;
    case 'o':
      f->o = 1;
      break;
    default:
      break;
  }
}

// разбор флагов командной строки
void parse_flags(int argc, char *argv[], flags *f, char *patterns[],
                 int *patterns_count) {
  for (int i = 1; i < argc; i++) {
    if (argv[i][0] == '-' && argv[i][1] != '\0') {
      if (argv[i][1] == 'e' && argv[i][2] == '\0') {
        if (i + 1 < argc) {
          add_pattern(patterns, patterns_count, argv[i + 1]);
          f->e = 1;
          i = i + 1;
        }
      } else if (argv[i][1] == 'f' && argv[i][2] == '\0') {
        if (i + 1 < argc) {
          load_patterns_from_file(patterns, patterns_count, argv[i + 1]);
          f->f = 1;
          i = i + 1;
        }
      } else {
        for (int j = 1; argv[i][j] != '\0'; j++) {
          if (is_valid_flag(argv[i][j]) == 1) {
            set_flag(argv[i][j], f);
          }
        }
      }
    }
  }
}

// извлечение шаблона из аргументов (если не задан через -e)
void extract_pattern(int argc, char *argv[], char *patterns[],
                     int *patterns_count) {
  if (*patterns_count == 0) {
    for (int i = 1; i < argc; i++) {
      if (argv[i][0] != '-') {
        add_pattern(patterns, patterns_count, argv[i]);
        break;
      }
    }
  }
}

// извлечение списка файлов из аргументов
void extract_files(int argc, char *argv[], char *files[], int *file_count,
                   char *patterns[] __attribute__((unused)), int patterns_count,
                   flags *f) {
  int pattern_used = 0;
  *file_count = 0;

  for (int i = 1; i < argc; i++) {
    int is_e_flag =
        (argv[i][0] == '-' && argv[i][1] == 'e' && argv[i][2] == '\0');
    int is_f_flag =
        (argv[i][0] == '-' && argv[i][1] == 'f' && argv[i][2] == '\0');

    if (is_e_flag == 1) {
      i = i + 1;
      continue;
    }

    if (is_f_flag == 1) {
      i = i + 1;
      continue;
    }

    if (argv[i][0] != '-') {
      if (pattern_used == 0 && patterns_count == 1 && f->e == 0 &&
          *file_count == 0) {
        pattern_used = 1;
      } else {
        files[*file_count] = argv[i];
        *file_count = *file_count + 1;
      }
    }
  }
}

// освобождение памяти из-под шаблонов
void free_patterns(char *patterns[], int patterns_count) {
  for (int i = 0; i < patterns_count; i++) {
    free(patterns[i]);  // освобождаем память
  }
}

// обработка одного файла
void process_file(const char *filename, flags *f, char *patterns[],
                  int patterns_count, int file_count) {
  FILE *file;
  int is_stdin = 0;

  if (strcmp(filename, "-") == 0) {  // сравниваем строки если одинаковые 0
    file = stdin;  // ввод
    is_stdin = 1;
  } else {
    file = fopen(filename, "r");  // read
  }

  if (file == NULL) {
    if (f->s == 0) {
      fprintf(stderr, "s21_grep: %s: No such file or directory\n", filename);
    }
    return;
  }

  char line[4096];
  int line_num = 1;
  int match_count = 0;  // счётчик совпавших строк
  int file_printed = 0;

  // читаем строку из файла сохраняем в массив символов
  while (fgets(line, sizeof(line), file) != NULL) {
    int len = strlen(line);
    if (len > 0 && line[len - 1] == '\n') {
      line[len - 1] = '\0';
      len--;
    }
    // 1 (есть совпадение) или 0 (нет совпадения), f->i-игнорируем регистр
    int is_match = match_pattern(line, patterns, patterns_count, f->i);

    if (f->v == 1) {
      // inVert-инверсия показывает строки где нет совпадения
      is_match = !is_match;
    }

    if (is_match == 1) {
      match_count = match_count + 1;

      // list files- список имена файлов
      if (f->l == 1 && file_printed == 0) {
        // строка формата для вывода строки с переводом строки
        printf("%s\n", filename);
        file_printed = 1;
      }

      if (f->c == 0 && f->l == 0) {
        // f-Указатель на структуру с флагами
        print_match(filename, line_num, line, f, patterns, patterns_count,
                    file_count);
      }
    }

    line_num = line_num + 1;
  }

  // включен ли флаг c
  if (f->c == 1 && f->l == 0) {
    if (file_count > 1 && f->h == 0) {
      // "%s:"-строка формата для функции printf,
      // выводит строку(%s), сразу после неё двоеточие(:)
      printf("%s:", filename);
    }
    printf("%d\n", match_count);
  }

  if (is_stdin == 0) {  // ввод
    // закрытие файлового потока, закрываем ранее открытый файл
    // освобождаем память
    fclose(file);
  }
}

// количество аргументов командной строки-argc,
// argv-массив аргументов командной строки
int main(int argc, char *argv[]) {
  flags f;
  // паттерны программирования-шаблоны проектирования
  char *patterns[100];
  char *files[100];
  int patterns_count = 0;
  int file_count = 0;

  init_flags(&f);  // обнуляем все флаги
  parse_flags(argc, argv, &f, patterns, &patterns_count);  // разбор флагов
  extract_pattern(argc, argv, patterns, &patterns_count);  // извлечение шаблона
  extract_files(argc, argv, files, &file_count, patterns, patterns_count,
                &f);  // извлечение файлов

  if (file_count == 0) {
    process_file("-", &f, patterns, patterns_count, 1);
  } else {
    for (int i = 0; i < file_count; i++) {
      // передаём адрес структуры
      process_file(files[i], &f, patterns, patterns_count, file_count);
    }
  }

  free_patterns(patterns, patterns_count);  // освобождаем память
  return 0;
}