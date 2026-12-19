#include <QGuiApplication>
#include <QQmlEngine>
#include <Windows.h>
#include <intrin.h>
#include "functions.hpp"
#include <cstdlib>
#include <cstddef>
#include <qquickwindow.h>
#include <QHash>

QHash <QImage::Format, long long>BPCTable;

enum class ERROR_CODES : ushort{
    INVALID_OP = 0B000000000000001,
    INVALID_REGISTER = 0B000000000000010,
    PC_TOO_LARGE = 0B0000000000000100,
    NO_STATE =0B0000000000001000,



    OK = 0B1000000000000000,
};

struct EM_STATE{

    bool slowdown = false;
    bool run = false;
    bool pause = true;
    ushort error_flag = 0x0000;
    unsigned long PC = 0;
    unsigned long PC_MAX = 100;
    int m_REGISTERS[64]{};
    int m_deviceRegisters[16]{};
    char m_RAM[(ushort)0xFFFF]{}; // might add plumbing for extended addressing?
    void (*funs[ushort(0xFF)]) (ubyte, ubyte, ubyte) = {
        nullptr
    };
    int* program = (int*)this ->m_RAM; // this will be incremented until PC_MAX is hit.

    ushort viewportwidth = 640;
    ushort viewportHeight = 480;
    QImage::Format format = QImage::Format::Format_RGB16;
    ubyte* m_VMEM = nullptr;
    QImage* bufInst = nullptr; // may be created after this is spun up.

    // virtual void pre_routine(ulong PC =0);
    // virtual void post_routine(ulong PC = 0); // may be overridden to handle events.
    inline void incrementPC()noexcept{
        // pre_routine(this ->PC);
        this ->PC+=1;
        // post_routine(this ->PC);
    }

    inline long readInstruction()noexcept{return *(this->program + PC);}
    // use these functions in place of reading and incrementing values directly,
};


void (*funs[(ushort) 0xFF]) (ubyte, ubyte, ubyte) = {
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    NO_OP,
    PAUSE,

};

DWORD event_loop_emulator(LPVOID lParam){

    EM_STATE* EM_state = static_cast<EM_STATE*>(lParam);
    if(EM_state == nullptr)ExitThread(0);

    while(EM_state->pause == true)_mm_pause();

    while(EM_state->run == true && (EM_state->PC != EM_state->PC_MAX)){
        if(EM_state->slowdown == true)_mm_pause();
        int instruction = (EM_state->readInstruction());
        if(funs[instruction>>24] == nullptr){
            EM_state->error_flag |= static_cast<ushort>(ERROR_CODES::INVALID_OP);
            EM_state->pause = true;
        }

        funs[instruction>>24](instruction>>16,instruction>>8,instruction);

        EM_state->incrementPC();
    }
    ExitThread((DWORD)ERROR_CODES::OK);
}


namespace GLB_dat{

EM_STATE* global_inst = nullptr;

};



int main(int argc, char *argv[])
{

    QCoreApplication::setAttribute(Qt::AA_DisableShaderDiskCache);
    QGuiApplication::setDesktopSettingsAware(false);
    qputenv("QSG_RHI_DISABLE_SHADER_DISK_CACHE", "1"); //Really? We had to do the Attribute AND environment variable?
    QSurfaceFormat::defaultFormat().setSamples(-1);
    QSurfaceFormat::defaultFormat().setSwapInterval(0);
    QQuickWindow::setTextRenderType(QQuickWindow::TextRenderType::NativeTextRendering);
    QCoreApplication::setAttribute(Qt::AA_CompressHighFrequencyEvents);
    QCoreApplication::setAttribute(Qt::AA_CompressTabletEvents);
    QGuiApplication::setHighDpiScaleFactorRoundingPolicy(Qt::HighDpiScaleFactorRoundingPolicy::Round);

    BPCTable.insert( QImage::Format::Format_RGB16, 2);
    BPCTable.insert( QImage::Format::Format_ARGB32_Premultiplied, 4);

    QGuiApplication app(argc, argv);
    EM_STATE* vmMain = new EM_STATE;
    vmMain->bufInst = new QImage(vmMain->m_VMEM, vmMain->viewportwidth, vmMain->viewportHeight, (vmMain->viewportwidth * BPCTable[vmMain->format] ), vmMain->format);
    GLB_dat::global_inst = vmMain;
    DWORD threadID = 0;


    CreateThread(NULL, 0, event_loop_emulator, &vmMain, 0, &threadID);

    // qDebug()<< "PAR1 RESULT: " << par1;
    bool result = funs[15] == nullptr;
    qDebug() << "NULL FUNC: " << result;
    QQuickWindow wnd;
    wnd.setWidth(640);
    wnd.setHeight(480);
    wnd.show();
    int return_val = QGuiApplication::exec();

    return return_val;
}
