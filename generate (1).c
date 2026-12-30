#include <stdio.h>
#include <string.h>

FILE *f;
char seen[19683];

int winner(const char *b) {
    int w[8][3] = {{0,1,2},{3,4,5},{6,7,8},{0,3,6},{1,4,7},{2,5,8},{0,4,8},{2,4,6}};
    for (int i = 0; i < 8; i++)
        if (b[w[i][0]] != '-' && b[w[i][0]] == b[w[i][1]] && b[w[i][1]] == b[w[i][2]])
            return b[w[i][0]];
    return 0;
}

int key(const char *b) {
    int k = 0;
    for (int i = 0; i < 9; i++) k = k * 3 + (b[i] == 'X' ? 1 : b[i] == 'O' ? 2 : 0);
    return k;
}

/* har possible board ka ek HTML screen banata hai */
void page(char *b) {
    int filled = 0, win = winner(b);
    if (seen[key(b)]) return;
    seen[key(b)] = 1;
    for (int i = 0; i < 9; i++) if (b[i] != '-') filled++;
    char turn = filled % 2 ? 'O' : 'X';

    /* pehle agle boards, taaki shuru wala screen sabse aakhir mein aaye */
    if (!win)
        for (int i = 0; i < 9; i++)
            if (b[i] == '-') { b[i] = turn; page(b); b[i] = '-'; }

    fprintf(f, "<input type='radio' name='g' id='g%s'%s><div class='s'>", b, filled ? "" : " checked");
    if (win) fprintf(f, "<h2>%c wins!</h2>", win);
    else if (filled == 9) fprintf(f, "<h2>It's a draw!</h2>");
    else fprintf(f, "<h2>%c's turn</h2>", turn);
    fprintf(f, "<div class='board'>");
    for (int i = 0; i < 9; i++) {
        if (b[i] == '-' && !win) {
            b[i] = turn;
            fprintf(f, "<label for='g%s'></label>", b);
            b[i] = '-';
        } else fprintf(f, "<b>%c</b>", b[i] == '-' ? ' ' : b[i]);
    }
    fprintf(f, "</div><label class='new' for='g---------'>New Game</label></div>\n");
}

int main(void) {
    char b[10] = "---------";
    f = fopen("tictactoe.html", "w");
    if (!f) return 1;
    fprintf(f, "<!DOCTYPE html><html><head><meta charset='utf-8'>"
      "<meta name='viewport' content='width=device-width, initial-scale=1'><title>Tic Tac Toe</title><style>"
      "body{font-family:Arial;text-align:center;background:#1e1e2f;color:white}"
      "input,.s{display:none}input:checked+.s{display:block}"
      ".board{display:grid;grid-template-columns:repeat(3,90px);gap:8px;justify-content:center}"
      ".board>*{display:block;height:90px;line-height:90px;font-size:48px;background:#34344e;border-radius:8px}"
      ".new{display:inline-block;margin-top:20px;padding:10px 20px;background:orange;color:black;border-radius:6px}"
      "</style></head><body><h1>Tic Tac Toe</h1>\n");
    page(b);
    fprintf(f, "</body></html>\n");
    fclose(f);
    return 0;
}
