#pragma once
#include <windows.h>

namespace nativefocus {
// Claims only report conflicts. The existing keyboard handler owns the toggle.
struct Hotkey {
    int (*claim)(HMODULE,const char*,const int*,int,const char*)=nullptr;
    void (*release)(int)=nullptr;

    void start(HMODULE self,int key=VK_END) {
        if (id>0 || !self || !claim || !release) return;
        id=claim(self,nullptr,&key,1,"Toggle FocusLoot");
    }
    void stop() {
        if (id>0 && release) release(id);
        id=0;
    }
private:
    int id=0;
};
} // namespace nativefocus
