#include<iostream>
#include<chrono>

using days = std::chrono::duration<uint64_t, std::ratio<3600 * 24, 1>>;



int main(int argc, char const *argv[]) {
    /* code */
    std::chrono::time_point tp = std::chrono::system_clock::now();
    std::cout <<  tp;

    return 0;
}
