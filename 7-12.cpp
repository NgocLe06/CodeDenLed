#include <iostream>
#include <cstring>
#include <cstdlib>

#ifdef _WIN32
    #include <windows.h>
    #define DELAY(ms) Sleep(ms)
#else
    #include <unistd.h>
    #define DELAY(ms) usleep((ms) * 1000)
#endif

using namespace std;

#define SetArray(x) SetPatternAddress((x), sizeof((x)))

class ParallelPort
{
private:
    unsigned int BaseAddress;
    unsigned char InDataPort1;
public:
    ParallelPort();
    ParallelPort(int baseaddress);
    void WritePort0(unsigned char data);
    void WritePort2(unsigned char data);
    unsigned char ReadPort1();
};

ParallelPort::ParallelPort()
{
    BaseAddress = 0x378;
    InDataPort1 = 0;
}

ParallelPort::ParallelPort(int baseaddress)
{
    BaseAddress = baseaddress;
    InDataPort1 = 0;
}

void ParallelPort::WritePort0(unsigned char data)
{
    // Simulate parallel port write - on modern systems, direct port access
    // requires special drivers or elevated privileges
    cout << "Writing to Port 0: 0x" << hex << (int)data << dec << endl;
}

void ParallelPort::WritePort2(unsigned char data)
{
    cout << "Writing to Port 2: 0x" << hex << (int)(data ^ 0x0B) << dec << endl;
}

unsigned char ParallelPort::ReadPort1()
{
    // Simulate reading from port
    InDataPort1 = 0;
    InDataPort1 ^= 0x80;
    InDataPort1 &= 0xF8;
    return InDataPort1;
}

class LEDs : public ParallelPort
{
private:
    unsigned char* PatternPtr;
    int PatternIndex;
    int MaxIndex;
public:
    LEDs();
    LEDs(int baseaddress);
    ~LEDs();
    void SetPatternAddress(unsigned char* pattern, int maxidx);
    void LightLEDs();
};

LEDs::LEDs()
{
    MaxIndex = 0;
    PatternIndex = 0;
    PatternPtr = NULL;
}

LEDs::LEDs(int baseaddress) : ParallelPort(baseaddress)
{
    MaxIndex = 0;
    PatternIndex = 0;
    PatternPtr = NULL;
}

LEDs::~LEDs()
{
    // Destructor (good practice)
}

void LEDs::SetPatternAddress(unsigned char* pattern, int maxidx)
{
    PatternPtr = pattern;
    MaxIndex = maxidx;
}

void LEDs::LightLEDs()
{
    if(MaxIndex == 0)
    {
        cout << "No Patterns to display " << endl;
        return;
    }
    
    cout << "Displaying LED patterns (press Enter to stop)..." << endl;
    cout << "Pattern sequence:" << endl;
    
    // Display patterns in a loop (simulated - no keyboard check in modern way)
    for(int cycles = 0; cycles < 20; cycles++) // Run for 20 cycles as demo
    {
        WritePort0(*(PatternPtr + PatternIndex++));
        
        if(PatternIndex == MaxIndex) 
            PatternIndex = 0;
        
        DELAY(500);
    }
    
    cout << "\nPattern display completed." << endl;
}

int main()
{
    LEDs Leds;
    unsigned char* LightPattern = NULL;
    int TempPattern;
    int n, i;
    
    cout << "Pass in the desired size of LightPattern => ";
    cin >> n;
    
    try
    {
        if(n < 1)
            throw(n);
        
        LightPattern = new unsigned char[n];
        
        if(LightPattern == NULL)
            throw("Memory error");
    }
    catch(int n)
    {
        cout << "Illegal number of elements requested" << endl;
        cout << "Array size defaults to 4" << endl;
        n = 4;
        LightPattern = new unsigned char[n];
    }
    catch(const char*)
    {
        cout << "Memory allocation failed " << endl;
        cout << "Terminating program " << endl;
        return 1;
    }
    
    cout << "Enter " << n;
    cout << " numbers in hex format (e.g., 0xFF) or decimal:" << endl;
    
    for(i = 0; i < n; i++)
    {
        cout << "Pattern[" << i << "]: ";
        cin >> hex >> TempPattern;
        *(LightPattern + i) = (unsigned char)TempPattern;
    }
    
    Leds.SetPatternAddress(LightPattern, n);
    Leds.LightLEDs();
    
    // Clean up
    delete[] LightPattern;
    
    return 0;
}