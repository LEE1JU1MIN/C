// RPN電卓プログラム
#include <errno.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PROMPT "2600220487-7 LEEJUMIN"
#define BUF_SIZE 80
#define ERROR "\033[35m"
#define GREEN "\033[1;32m"
#define RESET "\033[m"
#define TITLE "\033[33m"
#define PI 3.14159265358979323846
#define START_DEF ":"
#define END_DEF ";"
#define WORD_FILENAME ".pcalc_def"

// スタックノードの構造体
struct node {
  double value;
  struct node* next;
};

// スタックの構造体
struct stack {
  struct node* top;
};

// 新しいスタックを作成する関数
struct stack* stack_new() {
  struct stack* st = malloc(sizeof(struct stack));
  if (st == NULL) {
    fprintf(stderr, "Memory allocation failed.\n");
    exit(1);
  }
  st->top = NULL;
  return st;
};

int show_stack = 0;

struct operator {
  char* opstr;
  void (*fp)(struct stack* st);
};

// スタックから値を取り出す関数
double stack_pop(struct stack* st) {
  if (st->top == NULL) {
    printf(ERROR "Stack is empty.\n" RESET);
    return NAN;
  } else {
    double v = st->top->value;
    struct node* temp = st->top->next;
    free(st->top);
    st->top = temp;
    return v;
  }
};

void stack_push(struct stack* st, double value) {
  struct node* nd = malloc(sizeof(struct node));
  if (nd == NULL) {
    fprintf(stderr, "Memory allocation failed.\n");
    exit(1);
  }
  nd->value = value;
  nd->next = st->top;
  st->top = nd;
};

void stack_print(struct stack* st) {
  printf(TITLE "------ top ------\n" RESET);
  struct node* nd = st->top;
  for (; nd != NULL; nd = nd->next) {
    printf("%lf\n", nd->value);
  }
  printf(TITLE "------ bottom ------\n" RESET);
};

int stack_is_empty(struct stack* st) { return st->top == NULL; }

double stack_peek(struct stack* st) {
  if (st->top == NULL) {
    return NAN;
  } else {
    return st->top->value;
  }
}

int stack_size_geq(struct stack* st, int n) {
  struct node* nd = st->top;
  for (int i = 0; i < n; i++) {
    if (nd == NULL) {
      return 0;
    }
    nd = nd->next;
  }
  return 1;
}

// 階乗を計算する関数
double factorial(double d) {
  if (d == 0.0) {
    return 1.0;
  } else {
    return d * factorial(d - 1.0);
  }
}

// 加算演算子
void op_add(struct stack* st) {
  if (st->top == NULL || st->top->next == NULL) {
    printf(ERROR "足し算ができないです。\n" RESET);
    stack_push(st, NAN);
    return;
  }
  double b = stack_pop(st);
  double a = stack_pop(st);
  stack_push(st, a + b);
}

void op_subtract(struct stack* st) {
  if (st->top == NULL || st->top->next == NULL) {
    printf(ERROR "引き算ができないです。\n" RESET);
    stack_push(st, NAN);
    return;
  }
  double b = stack_pop(st);
  double a = stack_pop(st);
  stack_push(st, a - b);
}

void op_multiply(struct stack* st) {
  if (st->top == NULL || st->top->next == NULL) {
    printf(ERROR "掛け算ができないです。\n" RESET);
    stack_push(st, NAN);
    return;
  }
  double b = stack_pop(st);
  double a = stack_pop(st);
  stack_push(st, a * b);
}

void op_divide(struct stack* st) {
  if (st->top == NULL || st->top->next == NULL) {
    printf(ERROR "割り算ができないです。\n" RESET);
    stack_push(st, NAN);
    return;
  }
  double b = stack_pop(st);
  double a = stack_pop(st);
  stack_push(st, a / b);
}

void op_square(struct stack* st) {
  if (st->top == NULL) {
    printf(ERROR "Stackが空いてます。\n" RESET);
    stack_push(st, NAN);
    return;
  }
  double x = stack_pop(st);
  stack_push(st, x * x);
}

void op_sin(struct stack* st) {
  if (st->top == NULL) {
    printf(ERROR "Stackが空いてます。\n" RESET);
    stack_push(st, NAN);
    return;
  }
  double x = stack_pop(st);
  stack_push(st, sin(x));
}

void op_cos(struct stack* st) {
  if (st->top == NULL) {
    printf(ERROR "Stackが空いてます。\n" RESET);
    stack_push(st, NAN);
    return;
  }
  double x = stack_pop(st);
  stack_push(st, cos(x));
}

void op_log(struct stack* st) {
  if (st->top == NULL) {
    printf(ERROR "Stackが空いてます。\n" RESET);
    stack_push(st, NAN);
    return;
  }
  double x = stack_pop(st);
  stack_push(st, log(x));
}

void op_inv(struct stack* st) {
  double d = stack_pop(st);

  if (d == 0.0) {
    printf(ERROR "inv の計算中に 0 で割ろうとしました。\n" RESET);
    stack_push(st, d);
  } else {
    stack_push(st, 1.0 / d);
  }
}

void op_fact(struct stack* st) {
  double x = stack_pop(st);

  if (x < 0.0 || floor(x) != x) {
    printf(ERROR "Factorialができないです。\n" RESET);
    stack_push(st, x);
    return;
  }

  if (x > 170.0) {
    stack_push(st, INFINITY);
    return;
  }

  stack_push(st, factorial(x));
}

void op_pi(struct stack* st) { stack_push(st, PI); }

void op_pop_print(struct stack* st) {
  if (stack_is_empty(st)) {
    printf("Stack is empty. \n");
  } else {
    double value = stack_pop(st);
    printf("%g\n", value);
  }
}

// スタック操作関数
void stack_swap(struct stack* st) {
  if (st->top != NULL && st->top->next != NULL) {
    struct node* d2 = st->top;
    struct node* d1 = d2->next;
    d2->next = d1->next;
    d1->next = d2;
    st->top = d1;
  } else {
    printf(ERROR "Swapができないです。\n" RESET);
  }
}

void stack_dup(struct stack* st) {
  if (st->top != NULL) {
    stack_push(st, st->top->value);
  } else {
    printf(ERROR "Dupができないです。\n" RESET);
  }
}

void stack_over(struct stack* st) {
  if (st->top != NULL && st->top->next != NULL) {
    double second = st->top->next->value;
    stack_push(st, second);
  } else {
    printf(ERROR "Overができないです。\n" RESET);
  }
}

void stack_rot(struct stack* st) {
  if (st->top != NULL && st->top->next != NULL && st->top->next->next != NULL) {
    struct node* d1 = st->top;
    struct node* d2 = d1->next;
    struct node* d3 = d2->next;

    d1->next = d3->next;
    d3->next = d1;
    d2->next = d3;
    st->top = d2;

  } else {
    printf(ERROR "Rotができないです。\n" RESET);
  }
}

void stack_drop(struct stack* st) {
  if (st->top != NULL) {
    stack_pop(st);
  } else {
    printf(ERROR "Dropができないです。\n" RESET);
  }
}

void stack_clear(struct stack* st) {
  while (!stack_is_empty(st)) {
    stack_pop(st);
  }
}

// コマンド関数
void cmd_show_stack(struct stack* st) {
  (void)st;
  show_stack = 1;
}

void cmd_hide_stack(struct stack* st) {
  (void)st;
  show_stack = 0;
}

void cmd_exit(struct stack* st) {
  stack_clear(st);
  free(st);
  printf("Bye...\n");
  printf("\033[m");
  exit(0);
}

// 計算モードの定義
enum calc_mode { EXEC_MODE, DEF_MODE };
enum calc_mode mode = EXEC_MODE;

void cmd_start_def(struct stack* st) { mode = DEF_MODE; }

void cmd_end_def(struct stack* st) {
  printf(ERROR "%s is not allowed in the EXEC mode.\n" RESET, END_DEF);
}

struct word {
  struct word* next;
  char* word;
  struct token* token_list;
};

struct token {
  char* token;
  struct token* next;
};

struct word* word_list = NULL;
char* def_word = NULL;

struct token def_token_list_head = {NULL, NULL};
struct token* def_token_list = &def_token_list_head;

/* Forward declarations for functions defined later */
void define_word(char* tp);
void add_word(void);
void execute_token(char* tp, struct stack* st);
struct operator* find_op(char* name);

void process_input(char* buf, struct stack* st) {
  char* tp = strtok(buf, " \n\t");

  while (tp != NULL) {
    if (mode == DEF_MODE) {
      define_word(tp);
    } else {
      execute_token(tp, st);
    }
    tp = strtok(NULL, " \n\t");
  }
}

void define_word(char* tp) {
  /* 定義終了 */
  if (strcmp(tp, END_DEF) == 0) {
    add_word();
    mode = EXEC_MODE;
    return;
  }

  /* 定義モード中に ":" が来るのはおかしい */
  if (strcmp(tp, START_DEF) == 0) {
    printf("%s is not allowed.\n", START_DEF);
    return;
  }

  /* トークンを保存するためにコピーを作る */
  int len = (int)strlen(tp);
  char* token_str = (char*)malloc((len + 1) * sizeof(char));
  if (token_str == NULL) {
    fprintf(stderr, "Memory allocation failed.\n");
    exit(1);
  }
  strcpy(token_str, tp);

  /* まだ定義ワード名が未設定なら，最初のトークンはワード名 */
  if (def_word == NULL) {
    def_word = token_str;
  } else {
    /* 定義内容のトークンとしてリスト末尾に追加 */
    struct token* tl = (struct token*)malloc(sizeof(struct token));
    if (tl == NULL) {
      fprintf(stderr, "Memory allocation failed.\n");
      exit(1);
    }
    tl->token = token_str;
    tl->next = NULL;

    def_token_list->next = tl;
    def_token_list = tl;
  }
}

void add_word(void) {
  if (def_word == NULL) {
    printf("There is no defining word.\n");
    return;
  }

  struct word* w = (struct word*)malloc(sizeof(struct word));
  if (w == NULL) {
    fprintf(stderr, "Memory allocation failed.\n");
    exit(1);
  }

  w->word = def_word;
  w->token_list = def_token_list_head.next;

  w->next = word_list;
  word_list = w;
  def_token_list = &def_token_list_head;

  def_word = NULL;
  def_token_list_head.next = NULL;
}

struct word* search_word(char* token) {
  struct word* wl = word_list;

  while (wl != NULL) {
    if (strcmp(wl->word, token) == 0) {
      return wl;
    }
    wl = wl->next;
  }
  return NULL;
}

void execute_token(char* tp, struct stack* st) {
  struct word* wl = search_word(tp);
  if (wl != NULL) {
    struct token* tl = wl->token_list;
    while (tl != NULL) {
      execute_token(tl->token, st);
      tl = tl->next;
    }
    return;
  }

  char* endptr;
  errno = 0;
  double value = strtod(tp, &endptr);

  if (*endptr == '\0' && errno != ERANGE) {
    stack_push(st, value);
  } else {
    struct operator* op = find_op(tp);
    if (op == NULL) {
      printf(ERROR "Illegal operator: %s\n" RESET, tp);
    } else {
      (op->fp)(st);
    }
  }
}

void print_word_list() {
  struct word* wl = word_list;
  while (wl != NULL) {
    printf("Word: %s\n", wl->word);
    struct token* tl = wl->token_list;
    printf("  Tokens:");
    while (tl != NULL) {
      printf(" %s", tl->token);
      tl = tl->next;
    }
    printf("\n");
    wl = wl->next;
  }
}

// 単語リストをファイルに保存する関数
void save_word_list();
void cmd_save_word_list(struct stack* st) { save_word_list(); }
void load_word_list(struct stack* st);
void cmd_load_word_list(struct stack* st) { load_word_list(st); }
void save_word(FILE* fp, struct word* wl);

void save_word_list() {
  FILE* fp = fopen(WORD_FILENAME, "w");
  if (fp == NULL) {
    printf("File %s cannot be opened for write.\n", WORD_FILENAME);
    return;
  }
  save_word(fp, word_list);
  fclose(fp);
}

void save_word(FILE* fp, struct word* wl) {
  if (wl != NULL) {
    save_word(fp, wl->next);

    fprintf(fp, "%s %s\n", START_DEF, wl->word);
    struct token* tl = wl->token_list;
    while (tl != NULL) {
      fprintf(fp, " %s", tl->token);
      tl = tl->next;
    }
    fprintf(fp, " %s\n", END_DEF);
  }
}

// ファイルから単語リストを読み込む関数
void load_word_list(struct stack* st) {
  FILE* fp = fopen(WORD_FILENAME, "r");
  if (fp == NULL) {
    printf("File %s cannot be opened for read.\n", WORD_FILENAME);
    return;
  }
  while (1) {
    char buf[BUF_SIZE];  // ファイル読み込み用のバッファ．
    if (fgets(buf, sizeof(buf), fp) == NULL) {
      fclose(fp);
      return;
    }
    process_input(buf, st);
  }
}

// 演算子とコマンドの定義
struct operator operators[] = {
    // Arithmetic operators
    {"+", op_add},
    {"-", op_subtract},
    {"*", op_multiply},
    {"/", op_divide},
    {"sin", op_sin},
    {"cos", op_cos},
    {"log", op_log},
    {"inv", op_inv},
    {"fact", op_fact},
    {"pi", op_pi},
    {"square", op_square},
    {".", op_pop_print},

    // Stack manipulation operators
    {"swap", stack_swap},
    {"clear", stack_clear},
    {"dup", stack_dup},
    {"over", stack_over},
    {"rot", stack_rot},
    {"drop", stack_drop},

    // Command operators
    {"show", cmd_show_stack},
    {"hide", cmd_hide_stack},
    {"exit", cmd_exit},

    // Definition mode commands
    {START_DEF, cmd_start_def},
    {END_DEF, cmd_end_def},
    {"wordlist", (void (*)(struct stack*))print_word_list},

    // Save/load commands
    {"save", cmd_save_word_list},
    {"load", cmd_load_word_list},
};

// 演算子を名前で検索する関数
struct operator* find_op(char* name) {
  struct operator* ptr = operators;
  int size = sizeof(operators) / sizeof(struct operator);
  for (int i = 0; i < size; i++) {
    if (strcmp(ptr->opstr, name) == 0) {
      return ptr;
    }
    ptr++;
  }
  return NULL;
}

int main(void) {
  struct stack* st = stack_new();
  char buf[BUF_SIZE];

  while (1) {
    printf(PROMPT "%s> ", (mode == EXEC_MODE ? "" : "(定義モード)"));

    if (fgets(buf, sizeof(buf), stdin) == NULL) {
      break;
    }

    process_input(buf, st);

    if (show_stack) {
      stack_print(st);
    }
  }

  return 0;
}
