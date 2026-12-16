// 履歴の管理: 線形リストによる実装
// TODO と書かれた関数を実装してください
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "history.h"

// 線形リストの要素: コマンド1つ分
typedef struct command Command;
struct command {
    char str[COMMAND_LEN];  // コマンドの文字列
    Command *next;          // 次 (1つ新しい) のコマンド
};

struct history {
    Command *begin;  // 最も古いコマンド (履歴が空なら NULL)
};

History *init_history(void) {
    History *his = malloc(sizeof(History));
    if (his == NULL) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    his->begin = NULL;
    return his;
}

void free_history(History *his) {
    // TODO: すべての要素を解放してから、his を解放する

    if (his -> begin == NULL) {
        free(his);
    }
    else {
        Command *c = his -> begin;
        Command *a;  
        while (c -> next != NULL) {
            a = c;
            c = c -> next;
            free(a);
        }
        free (c);

        free(his);
    }
}

int push_history(History *his, const char *command) {
    // TODO: 要素を確保して、リストの末尾に追加する
    Command *new_command = (Command *)malloc(sizeof(Command));
    if (new_command == NULL) {
        return 0;
    }
    Command *c = his -> begin;
    strcpy(new_command -> str, command);
    new_command -> next = NULL;

    if (his -> begin == NULL) {
        his -> begin = new_command;
        return 1;
    }

    while (c -> next != NULL) {
        c = c -> next;
    }
    c -> next = new_command;
    return 1;
}

void pop_history(History *his) {
    // TODO: リストの末尾の要素を削除する

    if(his -> begin == NULL) {
        return;
    }

    else if (his -> begin ->next == NULL) {
        free (his -> begin);
        his -> begin = NULL;
        return;
    }

    Command *c = his -> begin;
    while (c -> next -> next != NULL) {
        c = c -> next;
    }
    free (c -> next);
    c -> next = NULL;
    
}

size_t count_history(const History *his) {
    // TODO: リストをたどって、要素の数を数える
    Command *c = his -> begin;
    int count = 0;
    while (c != NULL) {
        c = c -> next;
        ++count;
    }
    
    return count;
}

const char *get_history(const History *his, size_t i) {
    // TODO: 先頭から i 回進んだ要素の文字列を返す
    Command *c = his -> begin;
    for (int j = 0; j < i; ++j) {
        if (c == NULL) return NULL;
        c = c -> next;
    }
    if (c == NULL) return NULL;

    
    return c -> str;
}