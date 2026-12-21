#include "like_counter.h"
#include <iostream>

int main() {
    auto counter=LikeCounter::open("likes.txt");
    if(!counter)
    {
        std::cerr<<"Open failed: "<<counter.error()<<"\n";
        return 1;
    }

    std::cout<<"start: "<<(*counter)->count()<<"\n";
    for(int i=0;i<3;i++)
    {
        auto n=(*counter)->like();
        if(!n)
        {
            std::cerr<<"Open failed: "<<counter.error()<<"\n";
            return 1;            
        }
        std::cout<<"Liked -> "<<*n<<"\n";
    }
    return 0;
}