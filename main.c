#include "../brick_game/tetris/tetris.h"
#include "../gui/cli/frontend.h"

void tetris_game();
int main() {
  initscr();
  noecho();
  curs_set(0);
  keypad(stdscr, TRUE);
  timeout(40);
  srand((unsigned int)time(NULL));
  print_overlay();
  tetris_game();
  endwin();
  return 0;
}

void tetris_game() {
  GameInfo_t gameInfo;
  infoInit(&gameInfo);
  change_GameInfo_t(&gameInfo);
  int state = -1;
  UserAction_t sig = -1;
  game_loop(NULL, sig);

  while (state != EXIT_STATE && state != GAMEOVER) {
    if (state == START || state == MOVING || state == PAUSE) {
      sig = get_signal(getch());
    }

    state = game_loop(&gameInfo, sig);
    updateCurrentState();
  }
  if (state == GAMEOVER) {
    print_banner(&gameInfo);
    while (1) {
      sig = get_signal(getch());
      if (sig == Terminate) {
        break;
      }
    }
  }

  infoFree(&gameInfo);
}
