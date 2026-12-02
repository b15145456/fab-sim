// P01 — 指標地址與解參考
// 目標：分清 x、p、*p、&p、&x、r；pointer size vs pointee size
//
// 執行前先在 drills/p01/NOTES.md 寫預測，再編譯執行。
#include <iostream>

int main() {
    // TODO 1: 宣告 int x = 42; int* p = &x; int& r = x;

    // TODO 2: 印出 x、p、*p、r 的值，以及 &x、&p、&r
    //         提示：印位址用 static_cast<const void*>(...)

    // TODO 3: 印出 sizeof(x)、sizeof(p)、sizeof(*p)、sizeof(r)、sizeof(double*)

    // TODO 4: *p = 100; 之後再印 x 與 r

    // TODO 5: int y = 7; p = &y; *p = 1; 之後印 x、y（先預測！）

    return 0;
}
