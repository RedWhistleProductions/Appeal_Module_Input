#include "Plugin.h"
#include "Data_Source.h"
#include <stdexcept>

bool (*Set_Focus)(std::string Target) = nullptr;
void (*Toggle_Focus)() = nullptr;
bool (*Set_Focus_Mouse_Button)(std::string Button) = nullptr;
std::string (*Focus)() = nullptr;

bool (*Set_Controller_Deadzone)(int Percent);
void (*Set_Key_Repeat)(std::string Key, bool Enabled);
void (*Set_Mouse_Repeat)(std::string Button, bool Enabled);
void (*Set_Controller_Button_Repeat)(std::string Button, bool Enabled);
void (*Set_Controller_Button_Repeat_For)(int Controller, std::string Button, bool Enabled);

Plugin Module;
bool Module_Debug = false;

void (*Debug)(bool Enable);
void (*Set_Paths)(std::string Resources);
void (*Add_Control_Set)(std::string Name);
void (*Set_Control_Set)(std::string Name);
void (*Update)(std::string Control_Set);

void (*Bind_Key)(std::string Action, std::string Key);
void (*Bind_Mouse)(std::string Action, std::string Button);
void (*Bind_Button)(std::string Action, std::string Button);
void (*Bind_Axis)(std::string Action, std::string Axis);
void (*Unbind)(std::string Action);

bool (*Down)(std::string Action);
bool (*Pressed)(std::string Action);
bool (*Any_Pressed)() = nullptr;
bool (*Released)(std::string Action);
float (*Axis)(std::string Action);

int (*Mouse_X)();
int (*Mouse_Y)();
int (*Mouse_Delta_X)();
int (*Mouse_Delta_Y)();
int (*Mouse_Wheel)();
bool (*Mouse_Down)(std::string Button);
bool (*Mouse_Pressed)(std::string Button);
bool (*Mouse_Released)(std::string Button);

void (*Set_Key_Down)(std::string Key, std::string Function);
void (*Set_Key_Up)(std::string Key, std::string Function);
void (*Set_Mouse_Down)(std::string Button, std::string Function);
void (*Set_Mouse_Up)(std::string Button, std::string Function);
void (*Set_Controller_Button_Down)(std::string Button, std::string Function);
void (*Set_Controller_Button_Up)(std::string Button, std::string Function);
void (*Set_Controller_Axis)(std::string Axis, std::string Function);
void (*Open_Controller)(int Controller);
void (*Close_Controller)(int Controller);
bool (*Controller_Down)(int Controller, std::string Button);
bool (*Controller_Pressed)(int Controller, std::string Button);
bool (*Controller_Released)(int Controller, std::string Button);
int (*Controller_Axis)(int Controller, std::string Axis);
void (*Set_Controller_Button_Down_For)(int Controller, std::string Button, std::string Function);
void (*Set_Controller_Button_Up_For)(int Controller, std::string Button, std::string Function);
void (*Set_Controller_Axis_For)(int Controller, std::string Axis, std::string Function);
void (*Set_Controller_Axis_Range)(int Controller, std::string Axis, int Min, int Max, std::string Function);

template<typename T>
void Assign(std::string Name, T &Function)
{
    Module.Assign(Name, Function);
}

extern "C" void Init(std::string Name)
{
    Module.Load(Name);

    Assign("Set_Controller_Deadzone", Set_Controller_Deadzone);
    Assign("Set_Key_Repeat", Set_Key_Repeat);
    Assign("Set_Mouse_Repeat", Set_Mouse_Repeat);
    Assign("Set_Controller_Button_Repeat", Set_Controller_Button_Repeat);
    Assign("Set_Controller_Button_Repeat_For", Set_Controller_Button_Repeat_For);
    Assign("Debug", Debug);
    Assign("Set_Paths", Set_Paths);
    Assign("Add_Control_Set", Add_Control_Set);
    Assign("Set_Control_Set", Set_Control_Set);
    Assign("Update", Update);

    Assign("Bind_Key", Bind_Key);
    Assign("Bind_Mouse", Bind_Mouse);
    Assign("Bind_Button", Bind_Button);
    Assign("Bind_Axis", Bind_Axis);
    Assign("Unbind", Unbind);

    Assign("Down", Down);
    Assign("Pressed", Pressed);
    Assign("Any_Pressed", Any_Pressed);
    Assign("Released", Released);
    Assign("Axis", Axis);

    Assign("Mouse_X", Mouse_X);
    Assign("Mouse_Y", Mouse_Y);
    Assign("Mouse_Delta_X", Mouse_Delta_X);
    Assign("Mouse_Delta_Y", Mouse_Delta_Y);
    Assign("Mouse_Wheel", Mouse_Wheel);
    Assign("Mouse_Down", Mouse_Down);
    Assign("Mouse_Pressed", Mouse_Pressed);
    Assign("Mouse_Released", Mouse_Released);

    Assign("Set_Key_Down", Set_Key_Down);
    Assign("Set_Key_Up", Set_Key_Up);
    Assign("Set_Mouse_Down", Set_Mouse_Down);
    Assign("Set_Mouse_Up", Set_Mouse_Up);
    Assign("Set_Controller_Button_Down", Set_Controller_Button_Down);
    Assign("Set_Controller_Button_Up", Set_Controller_Button_Up);
    Assign("Set_Controller_Axis", Set_Controller_Axis);
    Assign("Open_Controller", Open_Controller);
    Assign("Close_Controller", Close_Controller);
    Assign("Controller_Down", Controller_Down);
    Assign("Controller_Pressed", Controller_Pressed);
    Assign("Controller_Released", Controller_Released);
    Assign("Controller_Axis", Controller_Axis);
    Assign("Set_Controller_Button_Down_For", Set_Controller_Button_Down_For);
    Assign("Set_Controller_Button_Up_For", Set_Controller_Button_Up_For);
    Assign("Set_Controller_Axis_For", Set_Controller_Axis_For);
    Assign("Set_Controller_Axis_Range", Set_Controller_Axis_Range);
    Assign("Set_Focus", Set_Focus);
    Assign("Toggle_Focus", Toggle_Focus);
    Assign("Set_Focus_Mouse_Button", Set_Focus_Mouse_Button);
    Assign("Focus", Focus);
}

extern "C" void Set_Function_Runner(void (*Run_Function)(std::string), void (*Run_Analog_Function)(std::string, int))
{
    void (*Plugin_Set_Function_Runner)(void (*Run_Function)(std::string), void (*Run_Analog_Function)(std::string, int));
    Module.Assign("Set_Function_Runner", Plugin_Set_Function_Runner);
    if(Plugin_Set_Function_Runner != nullptr)
    {
        Plugin_Set_Function_Runner(Run_Function, Run_Analog_Function);
    }
}

extern "C" void Shutdown()
{
    Module.Unload();
}

extern "C" void Interpreter(Data_Source *Data)
{
    std::string Command;
    *Data >> Command;

    if(Command == "Init")
    {
        std::string Name;
        *Data >> Name;
        Init(Name);
    }
    else if(Command == "Set_Focus")
    {
        std::string Target;
        *Data >> Target;
        if(!Set_Focus) throw std::runtime_error("Input plugin does not support Set_Focus");
        if(!Set_Focus(Target)) throw std::runtime_error("Input focus must be Game or GUI");
    }
    else if(Command == "Set_Focus_Mouse_Button")
    {
        std::string Button; *Data >> Button;
        if(!Set_Focus_Mouse_Button) throw std::runtime_error("Input plugin does not support Set_Focus_Mouse_Button");
        if(!Set_Focus_Mouse_Button(Button)) throw std::runtime_error("Focus mouse button must be Middle or None");
    }
    else if(Command == "Toggle_Focus")
    {
        if(!Toggle_Focus) throw std::runtime_error("Input plugin does not support Toggle_Focus");
        Toggle_Focus();
    }
    else if(Command == "Focus")
    {
        if(!Focus) throw std::runtime_error("Input plugin does not support Focus");
        Data->Return_Value(Focus());
    }
    else if(Command == "Debug")
    {
        std::string Value;
        *Data >> Value;
        if(Value == "1" || Value == "On" || Value == "on" || Value == "True" || Value == "true")
        {
            Module_Debug = true;
        }
        else if(Value == "0" || Value == "Off" || Value == "off" || Value == "False" || Value == "false")
        {
            Module_Debug = false;
        }
        if(Debug != nullptr) Debug(Module_Debug);
    }
    else if(Command == "Set_Paths")
    {
        std::string Resources;
        *Data >> Resources;
        Set_Paths(Resources);
    }
    else if(Command == "Add_Control_Set")
    {
        std::string Name;
        *Data >> Name;
        Add_Control_Set(Name);
    }
    else if(Command == "Set_Control_Set")
    {
        std::string Name;
        *Data >> Name;
        Set_Control_Set(Name);
    }
    else if(Command == "Update")
    {
        std::string Control_Set;
        *Data >> Control_Set;
        Update(Control_Set);
    }
    else if(Command == "Bind_Key")
    {
        std::string Action, Key;
        *Data >> Action;
        *Data >> Key;
        Bind_Key(Action, Key);
    }
    else if(Command == "Bind_Mouse")
    {
        std::string Action, Button;
        *Data >> Action;
        *Data >> Button;
        Bind_Mouse(Action, Button);
    }
    else if(Command == "Bind_Button")
    {
        std::string Action, Button;
        *Data >> Action;
        *Data >> Button;
        Bind_Button(Action, Button);
    }
    else if(Command == "Bind_Axis")
    {
        std::string Action, Axis_Name;
        *Data >> Action;
        *Data >> Axis_Name;
        Bind_Axis(Action, Axis_Name);
    }
    else if(Command == "Unbind")
    {
        std::string Action;
        *Data >> Action;
        Unbind(Action);
    }
    else if(Command == "Down")
    {
        std::string Action;
        *Data >> Action;
        // Publish once so this getter can also be used as an expression.
        if(Down == nullptr) throw std::runtime_error("Input getter is not initialized: Down");
        auto Value = Down(Action);
        Data->Return_Value(std::to_string(Value));
        if(Module_Debug) std::cout << Value << std::endl;
    }
    else if(Command == "Any_Pressed")
    {
        if(!Any_Pressed) throw std::runtime_error("Input plugin does not support Any_Pressed");
        Data->Return_Value(Any_Pressed() ? "1" : "0");
    }
    else if(Command == "Pressed")
    {
        std::string Action;
        *Data >> Action;
        // Publish once so this getter can also be used as an expression.
        if(Pressed == nullptr) throw std::runtime_error("Input getter is not initialized: Pressed");
        auto Value = Pressed(Action);
        Data->Return_Value(std::to_string(Value));
        if(Module_Debug) std::cout << Value << std::endl;
    }
    else if(Command == "Released")
    {
        std::string Action;
        *Data >> Action;
        // Publish once so this getter can also be used as an expression.
        if(Released == nullptr) throw std::runtime_error("Input getter is not initialized: Released");
        auto Value = Released(Action);
        Data->Return_Value(std::to_string(Value));
        if(Module_Debug) std::cout << Value << std::endl;
    }
    else if(Command == "Axis")
    {
        std::string Action;
        *Data >> Action;
        // Publish once so this getter can also be used as an expression.
        if(Axis == nullptr) throw std::runtime_error("Input getter is not initialized: Axis");
        auto Value = Axis(Action);
        Data->Return_Value(std::to_string(Value));
        if(Module_Debug) std::cout << Value << std::endl;
    }
    else if(Command == "Mouse_X")
    {
        // Publish once so this getter can also be used as an expression.
        if(Mouse_X == nullptr) throw std::runtime_error("Input getter is not initialized: Mouse_X");
        auto Value = Mouse_X();
        Data->Return_Value(std::to_string(Value));
        if(Module_Debug) std::cout << Value << std::endl;
    }
    else if(Command == "Mouse_Y")
    {
        // Publish once so this getter can also be used as an expression.
        if(Mouse_Y == nullptr) throw std::runtime_error("Input getter is not initialized: Mouse_Y");
        auto Value = Mouse_Y();
        Data->Return_Value(std::to_string(Value));
        if(Module_Debug) std::cout << Value << std::endl;
    }
    else if(Command == "Mouse_Delta_X")
    {
        // Publish once so this getter can also be used as an expression.
        if(Mouse_Delta_X == nullptr) throw std::runtime_error("Input getter is not initialized: Mouse_Delta_X");
        auto Value = Mouse_Delta_X();
        Data->Return_Value(std::to_string(Value));
        if(Module_Debug) std::cout << Value << std::endl;
    }
    else if(Command == "Mouse_Delta_Y")
    {
        // Publish once so this getter can also be used as an expression.
        if(Mouse_Delta_Y == nullptr) throw std::runtime_error("Input getter is not initialized: Mouse_Delta_Y");
        auto Value = Mouse_Delta_Y();
        Data->Return_Value(std::to_string(Value));
        if(Module_Debug) std::cout << Value << std::endl;
    }
    else if(Command == "Mouse_Wheel")
    {
        // Publish once so this getter can also be used as an expression.
        if(Mouse_Wheel == nullptr) throw std::runtime_error("Input getter is not initialized: Mouse_Wheel");
        auto Value = Mouse_Wheel();
        Data->Return_Value(std::to_string(Value));
        if(Module_Debug) std::cout << Value << std::endl;
    }
    else if(Command == "Mouse_Down")
    {
        std::string Button;
        *Data >> Button;
        // Publish once so this getter can also be used as an expression.
        if(Mouse_Down == nullptr) throw std::runtime_error("Input getter is not initialized: Mouse_Down");
        auto Value = Mouse_Down(Button);
        Data->Return_Value(std::to_string(Value));
        if(Module_Debug) std::cout << Value << std::endl;
    }
    else if(Command == "Mouse_Pressed")
    {
        std::string Button;
        *Data >> Button;
        // Publish once so this getter can also be used as an expression.
        if(Mouse_Pressed == nullptr) throw std::runtime_error("Input getter is not initialized: Mouse_Pressed");
        auto Value = Mouse_Pressed(Button);
        Data->Return_Value(std::to_string(Value));
        if(Module_Debug) std::cout << Value << std::endl;
    }
    else if(Command == "Mouse_Released")
    {
        std::string Button;
        *Data >> Button;
        // Publish once so this getter can also be used as an expression.
        if(Mouse_Released == nullptr) throw std::runtime_error("Input getter is not initialized: Mouse_Released");
        auto Value = Mouse_Released(Button);
        Data->Return_Value(std::to_string(Value));
        if(Module_Debug) std::cout << Value << std::endl;
    }
    else if(Command == "Set_Controller_Deadzone")
    {
        int Percent;
        *Data >> Percent;
        if(!Set_Controller_Deadzone) throw std::runtime_error("Input plugin does not support Set_Controller_Deadzone");
        Data->Return_Value(Set_Controller_Deadzone(Percent) ? "1" : "0");
    }
    else if(Command == "Set_Key_Repeat")
    {
        std::string Key;
        *Data >> Key;
        bool Enabled;
        *Data >> Enabled;
        if(!Set_Key_Repeat) throw std::runtime_error("Input plugin does not support Set_Key_Repeat");
        Set_Key_Repeat(Key, Enabled);
    }
    else if(Command == "Set_Mouse_Repeat")
    {
        std::string Button;
        *Data >> Button;
        bool Enabled;
        *Data >> Enabled;
        if(!Set_Mouse_Repeat) throw std::runtime_error("Input plugin does not support Set_Mouse_Repeat");
        Set_Mouse_Repeat(Button, Enabled);
    }
    else if(Command == "Set_Controller_Button_Repeat")
    {
        std::string Button;
        *Data >> Button;
        bool Enabled;
        *Data >> Enabled;
        if(!Set_Controller_Button_Repeat) throw std::runtime_error("Input plugin does not support Set_Controller_Button_Repeat");
        Set_Controller_Button_Repeat(Button, Enabled);
    }
    else if(Command == "Set_Controller_Button_Repeat_For")
    {
        int Controller;
        *Data >> Controller;
        std::string Button;
        *Data >> Button;
        bool Enabled;
        *Data >> Enabled;
        if(!Set_Controller_Button_Repeat_For) throw std::runtime_error("Input plugin does not support Set_Controller_Button_Repeat_For");
        Set_Controller_Button_Repeat_For(Controller, Button, Enabled);
    }
    else if(Command == "Set_Key_Down")
    {
        std::string Key, Function;
        *Data >> Key;
        *Data >> Function;
        Set_Key_Down(Key, Function);
    }
    else if(Command == "Set_Key_Up")
    {
        std::string Key, Function;
        *Data >> Key;
        *Data >> Function;
        Set_Key_Up(Key, Function);
    }
    else if(Command == "Set_Mouse_Down")
    {
        std::string Button, Function;
        *Data >> Button;
        *Data >> Function;
        Set_Mouse_Down(Button, Function);
    }
    else if(Command == "Set_Mouse_Up")
    {
        std::string Button, Function;
        *Data >> Button;
        *Data >> Function;
        Set_Mouse_Up(Button, Function);
    }
    else if(Command == "Set_Controller_Button_Down")
    {
        std::string Button, Function;
        *Data >> Button;
        *Data >> Function;
        Set_Controller_Button_Down(Button, Function);
    }
    else if(Command == "Set_Controller_Button_Up")
    {
        std::string Button, Function;
        *Data >> Button;
        *Data >> Function;
        Set_Controller_Button_Up(Button, Function);
    }
    else if(Command == "Set_Controller_Axis")
    {
        std::string Axis_Name, Function;
        *Data >> Axis_Name;
        *Data >> Function;
        Set_Controller_Axis(Axis_Name, Function);
    }
    else if(Command == "Open_Controller")
    {
        int Controller;
        *Data >> Controller;
        Open_Controller(Controller);
    }
    else if(Command == "Close_Controller")
    {
        int Controller;
        *Data >> Controller;
        Close_Controller(Controller);
    }
    else if(Command == "Controller_Down")
    {
        int Controller;
        std::string Button;
        *Data >> Controller;
        *Data >> Button;
        // Publish once so this getter can also be used as an expression.
        if(Controller_Down == nullptr) throw std::runtime_error("Input getter is not initialized: Controller_Down");
        auto Value = Controller_Down(Controller, Button);
        Data->Return_Value(std::to_string(Value));
        if(Module_Debug) std::cout << Value << std::endl;
    }
    else if(Command == "Controller_Pressed")
    {
        int Controller;
        std::string Button;
        *Data >> Controller;
        *Data >> Button;
        // Publish once so this getter can also be used as an expression.
        if(Controller_Pressed == nullptr) throw std::runtime_error("Input getter is not initialized: Controller_Pressed");
        auto Value = Controller_Pressed(Controller, Button);
        Data->Return_Value(std::to_string(Value));
        if(Module_Debug) std::cout << Value << std::endl;
    }
    else if(Command == "Controller_Released")
    {
        int Controller;
        std::string Button;
        *Data >> Controller;
        *Data >> Button;
        // Publish once so this getter can also be used as an expression.
        if(Controller_Released == nullptr) throw std::runtime_error("Input getter is not initialized: Controller_Released");
        auto Value = Controller_Released(Controller, Button);
        Data->Return_Value(std::to_string(Value));
        if(Module_Debug) std::cout << Value << std::endl;
    }
    else if(Command == "Controller_Axis")
    {
        int Controller;
        std::string Axis_Name;
        *Data >> Controller;
        *Data >> Axis_Name;
        // Publish once so this getter can also be used as an expression.
        if(Controller_Axis == nullptr) throw std::runtime_error("Input getter is not initialized: Controller_Axis");
        auto Value = Controller_Axis(Controller, Axis_Name);
        Data->Return_Value(std::to_string(Value));
        if(Module_Debug) std::cout << Value << std::endl;
    }
    else if(Command == "Set_Controller_Button_Down_For")
    {
        int Controller;
        std::string Button, Function;
        *Data >> Controller;
        *Data >> Button;
        *Data >> Function;
        Set_Controller_Button_Down_For(Controller, Button, Function);
    }
    else if(Command == "Set_Controller_Button_Up_For")
    {
        int Controller;
        std::string Button, Function;
        *Data >> Controller;
        *Data >> Button;
        *Data >> Function;
        Set_Controller_Button_Up_For(Controller, Button, Function);
    }
    else if(Command == "Set_Controller_Axis_For")
    {
        int Controller;
        std::string Axis_Name, Function;
        *Data >> Controller;
        *Data >> Axis_Name;
        *Data >> Function;
        Set_Controller_Axis_For(Controller, Axis_Name, Function);
    }
    else if(Command == "Set_Controller_Axis_Range")
    {
        int Controller, Min, Max;
        std::string Axis_Name, Function;
        *Data >> Controller;
        *Data >> Axis_Name;
        *Data >> Min;
        *Data >> Max;
        *Data >> Function;
        Set_Controller_Axis_Range(Controller, Axis_Name, Min, Max, Function);
    }
    else
    {
        if(Module_Debug) std::cout << "\tError: " << Command << " not found in Input Dictionary" << std::endl;
    }
}
