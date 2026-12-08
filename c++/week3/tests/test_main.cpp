#include "mini_test.h"

// ./build/tests      執行全部步驟
// ./build/tests 3    只執行步驟 3
int main(int argc, char** argv) { return mt::run_all(argc, argv); }
