#include "test_helpers.h"
#include "game.h"

int main(){
    setup();
    for(int i=1;i<=4;++i){
        play("g1f3");play("g8f6");play("f3g1");play("f6g8");
        check(canClaimThreefoldDraw()==(i>=2),"threefold threshold");
        check(isFivefoldRepetitionDraw()==(i>=4),"fivefold threshold");
    }
    check(halfmoveClock==16 && fullmoveNumber==9 && getGameResult()==DRAW_FIVEFOLD_REPETITION,"repetition and counters");
    fen("4k3/8/8/8/8/8/8/R3K3 w - - 99 50");
    play("a1a2");
    check(canClaimFiftyMoveDraw() && getGameResult()==ONGOING,"50-move claim");
    fen("4k3/8/8/8/8/8/8/R3K3 w - - 149 75");
    play("a1a2");
    check(isSeventyFiveMoveDraw() && getGameResult()==DRAW_SEVENTY_FIVE_MOVE,"75-move draw");
    fen("4k3/8/8/8/8/8/8/4K3 w - - 0 1");
    check(isInsufficientMaterial(),"bare kings");
    fen("7k/5Q2/6K1/8/8/8/8/8 b - - 0 1");
    check(getGameResult()==DRAW_STALEMATE,"stalemate");
    fen("7k/6Q1/5K2/8/8/8/8/8 b - - 150 75");
    check(getGameResult()==WHITE_WINS,"mate overrides 75-move draw");
}
