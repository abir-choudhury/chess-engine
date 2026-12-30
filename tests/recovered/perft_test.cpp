#include "test_helpers.h"
#include "perft.h"
#include <chrono>

int main(){
    setup();
    constexpr std::uint64_t expected[]={1,20,400,8902,197281,4865609};
    Snapshot start;
    for(int d=0; d<=5; ++d){
        auto begin=std::chrono::steady_clock::now();
        auto n=perft(d);
        double seconds=std::chrono::duration<double>(std::chrono::steady_clock::now()-begin).count();
        std::cout<<"Depth "<<d<<": "<<n<<" nodes in "<<seconds<<" s\n";
        check(n==expected[d],"starting perft "+std::to_string(d));
        check(start.unchanged(),"state restored");
    }
    std::cout<<"Starting position divide, depth 2:\n";
    perftDivide(2);
    check(start.unchanged(),"divide restores board");
}
