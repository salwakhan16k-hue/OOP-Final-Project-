#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <limits> // Required for clearing the input buffer securely

using namespace std;

// ==========================================
// 1. ABSTRACTION: Base Class (Interface)
// ==========================================
class AccessGuard {
public:
    // Functions marked as const because displaying shouldn't change object states
    virtual bool validate() = 0; 
    virtual void displayType() const = 0; 
    virtual ~AccessGuard() {} // Virtual destructor prevents memory leaks in polymorphism
};

// ==========================================
// 2. INHERITANCE: Derived Classes
// ==========================================
class HardwareGuard : public AccessGuard {
private:
    string authorizedHWID;
public:
    HardwareGuard() { 
        authorizedHWID = "HW-9900-PAK"; 
    }
    
    void displayType() const override {
        cout << "\n[SYSTEM] Running Hardware Signature Scan...";
    }
    
    bool validate() override {
        string inputID;
        cout << "\nEnter System Hardware ID: ";
        cin >> inputID;
        return (inputID == authorizedHWID);
    }
};

class LocationGuard : public AccessGuard {
private:
    string authorizedIP;
public:
    LocationGuard() { 
        authorizedIP = "192.168.1.1"; 
    }

    void displayType() const override {
        cout << "\n[SYSTEM] Running Network Location Verification...";
    }
    
    bool validate() override {
        string inputIP;
        cout << "\nEnter Authorized IP Address: ";
        cin >> inputIP;
        return (inputIP == authorizedIP);
    }
};

// ==========================================
// 3. ENCAPSULATION & FILE HANDLING: Secure Container
// ==========================================
class SecureContainer {
private:
    string fileName;
    string cachedData; 
    bool isCompromised;

public:
    SecureContainer(string fName) {
        fileName = fName;
        isCompromised = false;
        cachedData = "";
    }

    // --- FILE HANDLING: READ OPERATION ---
    bool loadFromFile() {
        ifstream infile;
        infile.open(fileName.c_str()); 
        
        if (!infile) {
            // Generates a fresh secure file template if it doesn't exist in directory
            cout << "[SYSTEM] '" << fileName << "' not found. Creating a fresh secure file..." << endl;
            
            ofstream outfile;
            outfile.open(fileName.c_str());
            if (outfile.is_open()) {
                outfile << "PROJECT_NEURO_WEATHER_V2_FINAL"; 
                outfile.close();
            }
            
            cachedData = "PROJECT_NEURO_WEATHER_V2_FINAL";
            return true;
        }

        getline(infile, cachedData);
        infile.close();
        return true;
    }

    void revealData() const {
        if (isCompromised) {
            cout << "\n------------------------------------------" << endl;
            cout << "CRITICAL ERROR: Hard Drive Data has been destroyed." << endl;
            cout << "Reason: Unauthorized Environment Detected." << endl;
            cout << "------------------------------------------" << endl;
            cout << "File Content Now: " << cachedData << endl;
        } else {
            cout << "\n==========================================" << endl;
            cout << "ACCESS GRANTED! Content Loaded From File: " << cachedData << endl;
            cout << "==========================================" << endl;
        }
    }

    // --- FILE HANDLING: OVERWRITE OPERATION (Suicide Logic) ---
    void selfDestruct() {
        // 1. Wipe cached memory variable
        cachedData = "01101001 01101110 01110110"; 
        isCompromised = true;

        // 2. Clear physical storage immediately using truncation stream
        ofstream outfile;
        outfile.open(fileName.c_str(), ios::trunc); 
        if (outfile.is_open()) {
            outfile << cachedData; 
            outfile.close();
        }

        cout << "\n>>> ALERT: SECURITY BREACH! <<<" << endl;
        cout << ">>> ACTION: Hard Drive File '" << fileName << "' Overwritten with Garbage Bits. <<<" << endl;
    }
};

// ==========================================
// 4. POLYMORPHISM & CONTROLLER
// ==========================================
class CipherPortal {
public:
    void processAccess(SecureContainer &file, const vector<AccessGuard*>& guards) {
        bool accessAllowed = true;

        cout << "=== CipherDNA Verification Portal ===" << endl;

        // Ensure current state of file is loaded safely
        file.loadFromFile();

        // Loop execution implementing Runtime Polymorphism
        for (size_t i = 0; i < guards.size(); i++) {
            guards[i]->displayType(); 
            
            if (!guards[i]->validate()) { 
                accessAllowed = false;
                
                // Safety clear of input buffer stream to handle typos or incorrect keystrokes safely
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                break; 
            }
            cout << "[+] Layer Cleared Successfully." << endl;
        }

        // Final Security Evaluation
        if (accessAllowed) {
            file.revealData();
        } else {
            file.selfDestruct();
            file.revealData(); 
        }
    }
};

// ==========================================
// MAIN FUNCTION
// ==========================================
int main() {
    // Initializing file target
    SecureContainer mySecureFile("secret_project.txt");

    // Instantiating standard protection guard checkpoints
    HardwareGuard hGuard;
    LocationGuard lGuard;

    // Loading addresses into reference vectors to drive abstraction layer loops
    vector<AccessGuard*> securityProtocol;
    securityProtocol.push_back(&hGuard);
    securityProtocol.push_back(&lGuard);

    // Initializing processing routine
    CipherPortal portal;
    portal.processAccess(mySecureFile, securityProtocol);

    return 0;
}
