#include <iostream>
#include <thread>
#include <chrono>
#include <conio.h>

using namespace std;

class ParallelPort
{
protected:
    unsigned int BaseAddress;
    unsigned char InDataPort1;

public:
    ParallelPort()
    {
        BaseAddress = 0x378;
        InDataPort1 = 0;
    }

    ParallelPort(int baseaddress)
    {
        BaseAddress = baseaddress;
        InDataPort1 = 0;
    }

    void WritePort0(unsigned char data)
    {
        // MÔ PHỎNG
        cout << "PORT DATA: ";
        for (int i = 7; i >= 0; i--)
            cout << ((data >> i) & 1);
        cout << endl;
    }
};

class LEDs : public ParallelPort
{
private:
    unsigned char Pattern[8];
    int PatternIndex;

public:
    LEDs()
    {
        for (int i = 0; i < 8; i++)
            Pattern[i] = 1 << i;
        PatternIndex = 0;
    }

    void LightLEDs()
    {
        cout << "Walking LED (press any key to stop)\n";
        while (!kbhit())
        {
            WritePort0(Pattern[PatternIndex++]);
            if (PatternIndex == 8)
                PatternIndex = 0;

            this_thread::sleep_for(chrono::milliseconds(500));
        }
        getch();
    }
};

int main()
{
    LEDs leds;
    leds.LightLEDs();

    cout << "Halted!\n";
    cout << "Press a key to continue\n";
    getch();

    leds.LightLEDs();
    return 0;
}

