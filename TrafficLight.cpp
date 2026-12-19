
#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <stdexcept>
#include "pico/stdlib.h"

using namespace std;

// LED CLASS
class LED {
private:
    int pin;
    bool verbose;
public:
    LED(int pin, bool verbose);
    void setState(bool state);
    void setVerbose(bool v);
    void init();
};

LED::LED(int pin, bool verbose) {
    this->pin = pin;
    this->verbose = verbose;
    init();
    if (verbose)
        cout << "LED constructed on pin " << pin << endl;
}

void LED::init() {
    gpio_init(pin);
    gpio_set_dir(pin, GPIO_OUT);
    setState(false);
}

void LED::setState(bool state) {
    gpio_put(pin, state);
    if (verbose)
        cout << "LED on pin " << pin
             << " set to " << (state ? "ON" : "OFF") << endl;
}

void LED::setVerbose(bool v) {
    verbose = v;
}

// SIGNAL CLASS
class SIGNAL {
private:
    LED green;
    LED yellow;
    LED red;
    LED pedestrianGreen;
    LED pedestrianRed;
    string state;
    bool verbose;

public:
    SIGNAL(int greenPin, int yellowPin, int redPin,
           int pedestrianGreenPin, int pedestrianRedPin, bool verbose);
    void next();
    void print();
    void setState(string newState);
    void setVerbose(bool v);
    void pedestrianCrossing();
};

SIGNAL::SIGNAL(int greenPin, int yellowPin, int redPin,
               int pedestrianGreenPin, int pedestrianRedPin, bool verbose)
    : green(greenPin, verbose),
      yellow(yellowPin, verbose),
      red(redPin, verbose),
      pedestrianGreen(pedestrianGreenPin, verbose),
      pedestrianRed(pedestrianRedPin, verbose)
{
    this->verbose = verbose;
    state = "green";
    setState("green");
}

void SIGNAL::setState(string newState) {
    if (newState != "red" && newState != "yellow" &&
        newState != "green" && newState != "walk") return;

    state = newState;

    green.setState(state == "green");
    yellow.setState(state == "yellow");
    red.setState(state == "red" || state == "walk");

    pedestrianGreen.setState(state == "walk");
    pedestrianRed.setState(state != "walk");
}

void SIGNAL::next() {
    if (state == "green")
        setState("yellow");
    else if (state == "yellow")
        setState("red");
    else
        setState("green");
}

void SIGNAL::print() {
    cout << "Traffic light: " << state << endl;

    if (state == "walk")
        cout << "Pedestrians: WALK" << endl;
    else
        cout << "Pedestrians: WAIT" << endl;
}

// PEDESTRIAN CROSSING SEQUENCE
void SIGNAL::pedestrianCrossing() {
    cout << "Pedestrian crossing requested!" << endl;

    cout << "Vehicle light: YELLOW" << endl;
    setState("yellow");
    sleep_ms(2000);

    cout << "Vehicle light: RED" << endl;
    setState("red");
    sleep_ms(1000);

    cout << "Pedestrians: WALK" << endl;
    setState("walk");
    sleep_ms(5000);

    cout << "Pedestrians: WAIT" << endl;
    setState("red");
    sleep_ms(1000);

    cout << "Vehicle light: GREEN" << endl;
    setState("green");

    cout << "Crossing complete." << endl;
}

void SIGNAL::setVerbose(bool v) {
    verbose = v;
    green.setVerbose(v);
    yellow.setVerbose(v);
    red.setVerbose(v);
    pedestrianGreen.setVerbose(v);
    pedestrianRed.setVerbose(v);
}

int main() {
    bool verbose = true;

    stdio_init_all();

    // PUSHBUTTON SETUP
    gpio_init(16);
    gpio_set_dir(16, GPIO_IN);
    gpio_pull_up(16);

    SIGNAL signal(15, 10, 5, 11, 12, verbose);

    // WAIT FOR USB SERIAL CONNECTION
    while (!stdio_usb_connected()) {
        sleep_ms(100);
    }

    string line;

    cout << "Traffic light system ready." << endl;
    cout << "Press the pedestrian button to cross." << endl;
    cout << ">" << flush;

    // SERIAL COMMAND LOOP
    while (true) {

        // CHECK PEDESTRIAN BUTTON
        if (gpio_get(16) == 0) {
            sleep_ms(50);

            if (gpio_get(16) == 0) {
                signal.pedestrianCrossing();

                // WAIT FOR BUTTON RELEASE
                while (gpio_get(16) == 0) {
                    sleep_ms(10);
                }

                cout << ">" << flush;
            }
        }

        // CHECK USB SERIAL INPUT
        int ch = getchar_timeout_us(0);

        if (ch == PICO_ERROR_TIMEOUT) {
            sleep_ms(5);
            continue;
        }

        // PROCESS COMMAND WHEN ENTER IS PRESSED
        if (ch == '\r' || ch == '\n') {
            if (line.empty()) continue;

            istringstream stream(line);
            vector<string> tokens;
            string word;

            while (stream >> word) {
                tokens.push_back(word);
            }

            line.clear();

            // STATE COMMAND
            if (tokens[0] == "state" && tokens.size() == 1) {
                signal.print();
            }

            // SET COMMAND
            else if (tokens[0] == "set" && tokens.size() == 2) {
                if (tokens[1] == "red" || tokens[1] == "yellow" ||
                    tokens[1] == "green" || tokens[1] == "walk") {
                    signal.setState(tokens[1]);
                    signal.print();
                } else {
                    cout << "Invalid state." << endl;
                }
            }

            // NEXT COMMAND
            else if (tokens[0] == "next" && tokens.size() == 1) {
                signal.next();
                signal.print();
            }

            // VERBOSE COMMAND
            else if (tokens[0] == "verbose" && tokens.size() == 2) {
                if (tokens[1] == "on" || tokens[1] == "off") {
                    verbose = (tokens[1] == "on");
                    signal.setVerbose(verbose);
                } else {
                    cout << "Use verbose on/off" << endl;
                }
            }

            // HELP COMMAND
            else if (tokens[0] == "help" && tokens.size() == 1) {
                cout << "Available commands:" << endl;
                cout << "state" << endl;
                cout << "set red" << endl;
                cout << "set yellow" << endl;
                cout << "set green" << endl;
                cout << "set walk" << endl;
                cout << "next" << endl;
                cout << "verbose on/off" << endl;
                cout << "help" << endl;
                cout << "exit" << endl;
            }

            // EXIT COMMAND
            else if (tokens[0] == "exit" && tokens.size() == 1) {
                cout << "Exiting program." << endl;
                break;
            }

            // INVALID COMMAND
            else {
                cout << "Invalid command. Type help for commands." << endl;
            }

            cout << ">" << flush;
        }

        // SAVE TYPED CHARACTERS
        else if (ch >= 32 && ch <= 126) {
            line += static_cast<char>(ch);
        }
    }

    return 0;
}
