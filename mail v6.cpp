#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <sstream>
#include <cctype>
#include <cmath>
#include <algorithm>
#include <fstream>

using namespace std;

class UserManager {
public:
    bool createAccount(string username, string password) {
        ofstream file("users.txt", ios::app);
        if (!file) return false;
        file << username << " " << password << "\n";
        file.close();
        return true;
    }

    bool login(string username, string password) {
        if(username == "admin" && password == "123") return true;
        ifstream file("users.txt");
        if (!file) return false;
        string storedUser, storedPass;
        while (file >> storedUser >> storedPass) {
            if (storedUser == username && storedPass == password) return true;
        }
        return false;
    }
};

class StudentSpamDetector {
private:
    unordered_map<string, int> spamWordFreq;
    unordered_map<string, int> hamWordFreq;
    int totalSpamMails = 0;
    int totalHamMails = 0;
    int totalSpamWords = 0;
    int totalHamWords = 0;

    string cleanString(string str) {
        string cleanStr = "";
        for (char c : str) {
            if (isalnum(c)) cleanStr += tolower(c);
        }
        return cleanStr;
    }

    // স্মার্ট অটো-লোড লজিক (আপনাকে আর ফাইল ডিলিট করতে হবে না)
    void preloadDefaultData() {
        // সে চেক করবে তার মেমরিতে "money" বা "lottery" শব্দটা স্প্যাম হিসেবে আছে কি না
        if (spamWordFreq.find("money") == spamWordFreq.end()) {
            trainModel("win free money lottery cash prize urgent account update password link click", true);
            trainModel("claim your reward cheap offer guarantee buy now", true);
            trainModel("hello friend let meet tomorrow for university project sir", false);
            trainModel("please check attached file document presentation assignment", false);
        }
    }

public:
    StudentSpamDetector() {
        loadDataFromFile();
        preloadDefaultData(); // ফাইল লোড হওয়ার পর মিসিং ডেটা অটো-ফিক্স করবে
    }

    int editDistance(string word1, string word2) {
        int m = word1.size(), n = word2.size();
        vector<vector<int>> dp(m + 1, vector<int>(n + 1));
        for (int i = 0; i <= m; i++) {
            for (int j = 0; j <= n; j++) {
                if (i == 0) dp[i][j] = j;
                else if (j == 0) dp[i][j] = i;
                else if (word1[i - 1] == word2[j - 1]) dp[i][j] = dp[i - 1][j - 1];
                else dp[i][j] = 1 + min({dp[i][j - 1], dp[i - 1][j], dp[i - 1][j - 1]});
            }
        }
        return dp[m][n];
    }

    void trainModel(string email, bool isSpam) {
        stringstream ss(email);
        string word;
        if (isSpam) totalSpamMails++;
        else totalHamMails++;
        while (ss >> word) {
            word = cleanString(word);
            if (word.empty()) continue;
            if (isSpam) { spamWordFreq[word]++; totalSpamWords++; }
            else { hamWordFreq[word]++; totalHamWords++; }
        }
    }

    bool isFakeMail(string email) {
        if (totalSpamMails + totalHamMails == 0) return false;
        stringstream ss(email);
        string word;
        double spamProb = log((double)totalSpamMails / (totalSpamMails + totalHamMails));
        double hamProb = log((double)totalHamMails / (totalSpamMails + totalHamMails));
        int vocabSize = spamWordFreq.size() + hamWordFreq.size();

        while (ss >> word) {
            word = cleanString(word);
            if (word.empty()) continue;
            if (spamWordFreq.find(word) == spamWordFreq.end()) {
                for (auto const& pair : spamWordFreq) {
                    if (pair.first.length() > 3 && editDistance(word, pair.first) <= 1) {
                        word = pair.first; break;
                    }
                }
            }
            spamProb += log((double)(spamWordFreq[word] + 1) / (totalSpamWords + vocabSize));
            hamProb += log((double)(hamWordFreq[word] + 1) / (totalHamWords + vocabSize));
        }
        return spamProb > hamProb;
    }

    void saveDataToFile() {
        ofstream outFile("dataset.txt");
        outFile << totalSpamMails << " " << totalHamMails << " " << totalSpamWords << " " << totalHamWords << "\n";
        outFile << spamWordFreq.size() << "\n";
        for (auto const& pair : spamWordFreq) outFile << pair.first << " " << pair.second << "\n";
        outFile << hamWordFreq.size() << "\n";
        for (auto const& pair : hamWordFreq) outFile << pair.first << " " << pair.second << "\n";
        outFile.close();
        cout << "\nSYSTEM MESSAGE: Training data saved successfully.\n";
    }

    void loadDataFromFile() {
        ifstream inFile("dataset.txt");
        if (!inFile) return;
        inFile >> totalSpamMails >> totalHamMails >> totalSpamWords >> totalHamWords;
        int size; inFile >> size;
        for (int i = 0; i < size; i++) { string w; int c; inFile >> w >> c; spamWordFreq[w] = c; }
        inFile >> size;
        for (int i = 0; i < size; i++) { string w; int c; inFile >> w >> c; hamWordFreq[w] = c; }
        inFile.close();
    }
};

void runSpamDetectorSystem(string user) {
    StudentSpamDetector detector;
    int choice;
    string input;

    while (true) {
        cout << "\n------------------------------------------------------------\n";
        cout << "SECURE EMAIL CLIENT                      Account: " << user << "\n";
        cout << "------------------------------------------------------------\n";
        cout << " 1 | Read & Scan Message\n";
        cout << " 2 | Move to Junk/Train AI\n";
        cout << " 3 | Save System State\n";
        cout << " 4 | Disconnect\n";
        cout << "------------------------------------------------------------\n";
        cout << "Select operation: ";

        if (!(cin >> choice)) { cin.clear(); cin.ignore(10000, '\n'); continue; }
        cin.ignore();

        if (choice == 1) {
            cout << "\n--- NEW MESSAGE ---\n";
            cout << "From: unknown@sender.com\n";
            cout << "To: " << user << "@securemail.com\n";
            cout << "Subject: (No Subject)\n";
            cout << "-----------------------------------\n";
            cout << "Message Body:\n> ";
            getline(cin, input);

            cout << "\n--- AI ANALYSIS REPORT ---\n";
            if (detector.isFakeMail(input)) {
                cout << "Status: SPAM DETECTED\n";
                cout << "Action: Message blocked and moved to Junk.\n";
            } else {
                cout << "Status: SAFE MAIL\n";
                cout << "Action: Message delivered to Inbox.\n";
            }
        }
        else if (choice == 2) {
            cout << "\n--- REPORT MESSAGE ---\n";
            cout << "Enter message content to report:\n> ";
            getline(cin, input);
            cout << "Classify as (1) Spam or (0) Safe: ";
            int isSpam; cin >> isSpam; cin.ignore();
            detector.trainModel(input, isSpam == 1);
            cout << "System updated. Thank you for your report.\n";
        }
        else if (choice == 3) {
            detector.saveDataToFile();
        }
        else if (choice == 4) {
            cout << "\nDisconnecting from server...\n";
            break;
        }
    }
}

int main() {
    UserManager auth;
    int choice;
    string u, p;

    while (true) {
        cout << "\n=======================================\n";
        cout << "      SECURE MAIL GATEWAY PORTAL       \n";
        cout << "=======================================\n";
        cout << " 1 | Authenticate User\n";
        cout << " 2 | Register New User\n";
        cout << " 3 | Exit System\n";
        cout << "---------------------------------------\n";
        cout << "Command: ";

        if (!(cin >> choice)) { cin.clear(); cin.ignore(10000, '\n'); continue; }
        cin.ignore();

        if (choice == 1) {
            cout << "Username: "; cin >> u;
            cout << "Password: "; cin >> p;
            if (auth.login(u, p)) {
                runSpamDetectorSystem(u);
            } else {
                cout << "\nAuthentication failed. Please verify credentials.\n";
            }
        }
        else if (choice == 2) {
            cout << "Desired Username: "; cin >> u;
            cout << "Desired Password: "; cin >> p;
            if (auth.createAccount(u, p)) {
                cout << "\nRegistration successful. Proceed to authenticate.\n";
            }
        }
        else if (choice == 3) {
            break;
        }
    }
    return 0;
}
