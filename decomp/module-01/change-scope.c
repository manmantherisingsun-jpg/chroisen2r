#include "../include/frame-buffer.h"
#include "../include/map.h"
#include "../include/graphics-state.h"
#include "../include/options.h"
#include "../include/geometry.h"
#include "../include/image.h"










extern int GetMenuStateVal(int depth);
extern FrameBuffer *MC_grpCreateOffScreenFrameBuffer(int width, int height);
extern void DecideRelPos(void);

/* ChangeScope 0x13920, 208 bytes */
void ChangeScope(void)
{
    if (GetMenuStateVal(0) == 3) {
        m_ScopeRate = 150;
    } else {
        switch (MyOption.bytes[107]) {
        case 0:
            m_ScopeRate = 200;
            break;
        case 1:
            m_ScopeRate = 150;
            break;
        case 2:
            m_ScopeRate = 100;
            ScreenSize_Scoped.values[0] = (ScreenSize.values[0] * 100 + 99) / 100;
            if (cumap.width * 20 < ScreenSize_Scoped.values[0]) {
                m_ScopeRate = 150;
            }
            break;
        }
    }
    ScreenSize_Scoped.values[0] = (ScreenSize.values[0] * 100 + m_ScopeRate - 1) / m_ScopeRate;
    ScreenSize_Scoped.values[1] = (ScreenSize.values[1] * 100 + m_ScopeRate - 1) / m_ScopeRate;
    offScreenBuffer_Scoped.buffer = MC_grpCreateOffScreenFrameBuffer(ScreenSize_Scoped.values[0], ScreenSize_Scoped.values[1]);
    pOffScreenBuffer_Scoped.width = ScreenSize_Scoped.values[0];
    pOffScreenBuffer_Scoped.pixels = offScreenBuffer_Scoped.buffer->pixels;
    pOffScreenBuffer_Scoped.height = ScreenSize_Scoped.values[1];
    DecideRelPos();
}
