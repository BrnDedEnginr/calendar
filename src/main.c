#include <locale.h>
#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define TOP_LEFT_BORDER "▛"
#define TOP_RIGHT_BORDER "▜"
#define TOP_BORDER "▀"
#define LEFT_BORDER "▌"
#define RIGHT_BORDER "▐"
#define BOTTOM_LEFT_BORDER "▙"
#define BOTTOM_RIGHT_BORDER "▟"
#define BOTTOM_BORDER "▄"

#define WIDTH 23
#define HEIGHT 11

void draw_border(void) {
  attron(COLOR_PAIR(3));
  for (int i = 1; i < WIDTH; i++) {
    mvprintw(0, i, TOP_BORDER);
    mvprintw(HEIGHT, i, BOTTOM_BORDER);
  }
  for (int i = 1; i < HEIGHT; i++) {
    mvprintw(i, 0, LEFT_BORDER);
    mvprintw(i, WIDTH, RIGHT_BORDER);
  }
  mvprintw(0, 0, TOP_LEFT_BORDER);
  mvprintw(HEIGHT, 0, BOTTOM_LEFT_BORDER);
  mvprintw(0, WIDTH, TOP_RIGHT_BORDER);
  mvprintw(HEIGHT, WIDTH, BOTTOM_RIGHT_BORDER);
  attroff(COLOR_PAIR(3));
}

void render_title(char *title) {
  int len = strlen(title);
  int pad = (WIDTH - len) / 2 + 1;

  attron(COLOR_PAIR(4));
  mvprintw(0, 0 + pad, title);
  attroff(COLOR_PAIR(4));
}

void render_weekdays(void) {
  const char *weekdays[] = {"Mo", "Tu", "We", "Th", "Fr", "Sa", "Su"};
  for (int i = 0; i < 7; i++) {
    mvprintw(2, 2 + (i * 3), weekdays[i]);
  }
}

int get_days_in_month(int month, int year) {
  int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
  if (month == 2 && (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0))) {
    return 29;
  }
  return days[month];
}

int get_start_weekday(int month, int year) {
  struct tm t = {0};
  t.tm_year = year;
  t.tm_mon = month;
  t.tm_mday = 1;
  mktime(&t);
  if (t.tm_wday == 0) {
    return 6;
  } else {
    return t.tm_wday - 1;
  }
}

void render_weeks(int month, int year, int current_day) {
  int start_weekday = get_start_weekday(month, year);
  int days_in_month = get_days_in_month(month, year);

  int num_of_weeks = (start_weekday + days_in_month + 6) / 7;

  int dates[6][7];
  for (int i = 0; i < num_of_weeks; i++) {
    for (int j = 0; j < 7; j++) {
      dates[i][j] = -1;
    }
  }
  int c = 1;
  for (int i = start_weekday; i < 7; i++) {
    dates[0][i] = c;
    c++;
  }
  int y = 1;
  int x = 0;
  while (c <= days_in_month) {
    dates[y][x] = c;
    x++;
    if (x == 7) {
      y++;
      x = 0;
    }
    c++;
  }

  for (int row = 0; row < num_of_weeks; row++) {
    for (int col = 0; col < 7; col++) {
      if (dates[row][col] == -1) {
        mvprintw(row + 4, 2 + (col * 3), "  ");
      } else {
        if (dates[row][col] == current_day) {
          attron(COLOR_PAIR(1));
          mvprintw(row + 4, 2 + (col * 3), "%2d", dates[row][col]);
          attroff(COLOR_PAIR(1));
        } else if (col == 5 || col == 6) {
          attron(COLOR_PAIR(2));
          mvprintw(row + 4, 2 + (col * 3), "%2d", dates[row][col]);
          attroff(COLOR_PAIR(2));
        } else {
          mvprintw(row + 4, 2 + (col * 3), "%2d", dates[row][col]);
        }
      }
    }
  }
}

int main(void) {
  setlocale(LC_ALL, "");
  initscr();
  cbreak();
  noecho();
  keypad(stdscr, TRUE);
  curs_set(0);

  if (has_colors()) {
    start_color();
    use_default_colors();
  }

  init_pair(1, COLOR_BLACK, COLOR_WHITE);
  init_pair(2, COLOR_RED, COLOR_BLACK);
  init_pair(3, COLOR_BLUE, COLOR_BLACK);
  init_pair(4, COLOR_WHITE, COLOR_BLUE);

  int rows, cols;
  getmaxyx(stdscr, rows, cols);

  time_t now = time(NULL);
  struct tm *t = localtime(&now);

  if (rows < HEIGHT || cols < WIDTH) {
    mvprintw(0, 0, "SCREEN TO SMALL");
  } else {
    draw_border();
  }

  const char *months[] = {"January",   "February", "March",    "April",
                          "May",       "June",     "July",     "August",
                          "September", "October",  "November", "December"};
  char title[32];
  snprintf(title, sizeof(title), "%s %d", months[t->tm_mon], t->tm_year + 1900);

  render_title(title);

  render_weekdays();

  render_weeks(t->tm_mon, t->tm_year, t->tm_mday);

  int ch;
  while ((ch = getch()) != 'q') {
    switch (ch) {
    case KEY_RESIZE:
      getmaxyx(stdscr, rows, cols);
      if (rows < HEIGHT + 1 || cols < WIDTH + 1) {
        erase();
        mvprintw(0, 0, "SCREEN TO SMALL");
        refresh();
      } else {
        erase();
        draw_border();
        render_title(title);
        render_weekdays();
        render_weeks(t->tm_mon, t->tm_year, t->tm_mday);
        refresh();
      }
      break;
    default:
      break;
    }
  }

  endwin();
  return EXIT_SUCCESS;
}
