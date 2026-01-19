#include <iostream>
#include <Windows.h>
#include "synthesizer.h"
#include "pd_bridge.h"

#pragma comment(lib, "winmm.lib") 

using  namespace std;

int main()
{
    cout << "=== PlugData Synthesizer ===" << endl;
    cout << "Initializing..." << endl;

 
    Synthesizer synth;

    PDBridge bridge(synth, "pd_patches/main.pd");

    bridge.start();

    cout << "Synthesizer ready!" << endl;
    cout << "Commands:" << endl;
    cout << "  note <midi>  - Play note (0-127)" << endl;
    cout << "  cutoff <hz>  - Set filter cutoff" << endl;
    cout << "  quit         - Exit" << endl;

   
    std::string command;
    while (true) {
      cout << ">> ";
      getline(cin, command);

        if (command.substr(0, 4) == "note") {
            int note = stoi(command.substr(5)); // чуть чуть фигни для инерфейса, просто для души 
            synth.noteOn(note);
        }
        else if (command.substr(0, 6) == "cutoff") {
            float cutoff = stof(command.substr(7));
            synth.setCutoff(cutoff);
        }
        else if (command == "quit") {
            break;
        }
    }

    return 0;
}