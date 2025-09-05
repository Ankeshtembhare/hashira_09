#include <iostream>
#include <vector>
#include <string>
using namespace std;

// Convert a number from any base to decimal
int convertToDecimal(string value, int base) {
    int result = 0;
    int power = 1;
    
    // Go from right to left
    for (int i = value.length() - 1; i >= 0; i--) {
        char digit = value[i];
        int digitValue;
        
        if (digit >= '0' && digit <= '9') {
            digitValue = digit - '0';
        } else if (digit >= 'A' && digit <= 'Z') {
            digitValue = digit - 'A' + 10;
        } else if (digit >= 'a' && digit <= 'z') {
            digitValue = digit - 'a' + 10;
        }
        
        result += digitValue * power;
        power *= base;
    }
    
    return result;
}

// Find the secret using Lagrange interpolation
int findSecret(vector<int> x_values, vector<int> y_values, int numPoints) {
    int secret = 0;
    
    // For each point, calculate its contribution to the secret
    for (int i = 0; i < numPoints; i++) {
        int numerator = 1;
        int denominator = 1;
        
        // Calculate the Lagrange basis polynomial at x = 0
        for (int j = 0; j < numPoints; j++) {
            if (i != j) {
                numerator *= (0 - x_values[j]);     // (0 - x_j)
                denominator *= (x_values[i] - x_values[j]); // (x_i - x_j)
            }
        }
        
        // Add this point's contribution
        secret += y_values[i] * numerator / denominator;
    }
    
    return secret;
}

// Simple function to extract number from string like "123"
string extractNumber(string text) {
    string result = "";
    bool foundQuote = false;
    
    for (int i = 0; i < text.length(); i++) {
        if (text[i] == '"') {
            if (foundQuote) break; // End of number
            foundQuote = true;     // Start of number
        } else if (foundQuote) {
            result += text[i];
        }
    }
    return result;
}

int main() {
    cout << "Paste your JSON input below and type 'END' on a new line when done:" << endl;
    
    string line;
    string fullInput = "";
    
    // Read input until user types "END"
    while (getline(cin, line)) {
        if (line == "END" || line == "end") {
            break;
        }
        fullInput += line + " ";
    }
    
    vector<int> x_coordinates;
    vector<int> y_coordinates;
    
    cout << "\nProcessing JSON input..." << endl;
    
    // Look for each numbered key in the JSON
    for (int key = 1; key <= 10; key++) { // Check keys 1 to 10
        string keyToFind = "\"" + to_string(key) + "\":";
        
        // Find this key in the input
        int keyPosition = fullInput.find(keyToFind);
        if (keyPosition == string::npos) continue; // Key not found
        
        // Make sure this is not inside the "keys" section
        string beforeKey = fullInput.substr(0, keyPosition);
        if (beforeKey.find("\"keys\"") != string::npos && 
            beforeKey.rfind("}") < beforeKey.rfind("\"keys\"")) {
            continue; // This key is inside the "keys" section, skip it
        }
        
        // Find the next closing brace after this key
        int nextBrace = fullInput.find("}", keyPosition);
        if (nextBrace == string::npos) continue;
        
        // Get the section for this key only
        string keySection = fullInput.substr(keyPosition, nextBrace - keyPosition);
        
        // Find base and value in this section only
        int basePosition = keySection.find("\"base\"");
        int valuePosition = keySection.find("\"value\"");
        
        if (basePosition == string::npos || valuePosition == string::npos) continue;
        
        // Extract base
        int baseStart = keySection.find(":", basePosition) + 1;
        int baseEnd = keySection.find(",", baseStart);
        if (baseEnd == string::npos) baseEnd = keySection.find("}", baseStart);
        string baseText = keySection.substr(baseStart, baseEnd - baseStart);
        string baseNumber = extractNumber(baseText);
        int base = stoi(baseNumber);
        
        // Extract value
        int valueStart = keySection.find(":", valuePosition) + 1;
        int valueEnd = keySection.length();
        string valueText = keySection.substr(valueStart, valueEnd - valueStart);
        string value = extractNumber(valueText);
        
        // Convert to decimal and store
        int decimalValue = convertToDecimal(value, base);
        
        x_coordinates.push_back(key);
        y_coordinates.push_back(decimalValue);
        
        cout << "Point: x=" << key << ", y=" << decimalValue 
             << " (from base " << base << " value '" << value << "')" << endl;
    }
    
    if (x_coordinates.size() < 2) {
        cout << "Error: Need at least 2 points!" << endl;
        return 1;
    }
    
    // Find the secret
    int secret = findSecret(x_coordinates, y_coordinates, x_coordinates.size());
    
    cout << "\nThe secret is: " << secret << endl;
    
    // Wait for user to press Enter before closing (Windows friendly)
    cout << "\nPress Enter to exit...";
    cin.get();
    
    return 0;
}
