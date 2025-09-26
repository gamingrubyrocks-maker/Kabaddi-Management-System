#include <iostream>
#include <string>
using namespace std;

// Base class for person details
class Person {
protected:
    string name;
    int age;
public:
    Person(string n = "", int a = 0) : name(n), age(a) {}
    void displayPerson() {
        cout << "Name: " << name << "\nAge: " << age << endl;
    }
};

// Derived class for player details
class Player : public Person {
protected:
    string position;
public:
    Player(string n = "", int a = 0, string p = "") : Person(n, a), position(p) {}
    void displayPlayer() {
        displayPerson();
        cout << "Position: " << position << endl;
    }
};

// Final derived class for stats
class KabaddiStats : public Player {
private:
    int raidPoints;
    int tacklePoints;
public:
    KabaddiStats(string n, int a, string p, int r, int t)
        : Player(n, a, p), raidPoints(r), tacklePoints(t) {}
    void displayStats() {
        cout << "\nKabaddi Player Profile\n";
        displayPlayer();
        cout << "Raid Points: " << raidPoints << "\nTackle Points: " << tacklePoints
             << "\nTotal Points: " << (raidPoints + tacklePoints) << endl;
    }
};

// Friend function example
class Team;
class PlayerFriend {
private:
    string name;
    int raidPoints;
    int tacklePoints;
public:
    PlayerFriend(string n, int raid, int tackle)
        : name(n), raidPoints(raid), tacklePoints(tackle) {}
    friend void displayPlayerStats(const PlayerFriend& p, const Team& t);
};

class Team {
private:
    string teamName;
    int totalPlayers;
public:
    Team(string tName, int tPlayers) : teamName(tName), totalPlayers(tPlayers) {}
    friend void displayPlayerStats(const PlayerFriend& p, const Team& t);
};

void displayPlayerStats(const PlayerFriend& p, const Team& t) {
    cout << "\nKabaddi Player Info\nTeam Name: " << t.teamName
         << "\nTotal Players: " << t.totalPlayers
         << "\nPlayer Name: " << p.name
         << "\nRaid Points: " << p.raidPoints
         << "\nTackle Points: " << p.tacklePoints
         << "\nTotal Points: " << p.raidPoints + p.tacklePoints << endl;
}

// Static member example
class KabaddiPlayerStatic {
private:
    string name;
    string position;
    int raids;
    static int totalPlayers;
public:
    KabaddiPlayerStatic(string n, string p, int r) : name(n), position(p), raids(r) {
        totalPlayers++;
    }
    void display() const {
        cout << "Player Name: " << name << ", Position: " << position << ", Raids: " << raids << endl;
    }
    static void showTotalPlayers() {
        cout << "Total Kabaddi Players: " << totalPlayers << endl;
    }
};
int KabaddiPlayerStatic::totalPlayers = 0;

// Operator overloading
class KabaddiPlayerOp {
    string name;
    int raids;
public:
    KabaddiPlayerOp(string n = "Unknown", int r = 0) : name(n), raids(r) {}
    void display() {
        cout << "Player: " << name << " | Raids: " << raids << endl;
    }
    KabaddiPlayerOp operator++() {
        ++raids;
        return *this;
    }
    KabaddiPlayerOp operator-() {
        return KabaddiPlayerOp(name, -raids);
    }
    KabaddiPlayerOp operator+(const KabaddiPlayerOp& other) {
        return KabaddiPlayerOp(name + " & " + other.name, raids + other.raids);
    }
};

// Function overloading
class KabaddiMatch {
public:
    void scoreRaid() {
        cout << "Raid successful. 1 point earned." << endl;
    }
    void scoreRaid(int defenders) {
        cout << "Raid successful against " << defenders << " defenders. Points earned: " << defenders << endl;
    }
    void scoreRaid(string playerName, int defenders) {
        cout << playerName << " scored against " << defenders << " defenders. Total points: " << defenders << endl;
    }
};

// Multiple inheritance
class PlayerInfo {
protected:
    string name;
    string position;
public:
    PlayerInfo(string n = "", string p = "") : name(n), position(p) {}
    void displayInfo() {
        cout << "Player Name: " << name << "\nPosition: " << position << endl;
    }
};

class PlayerStats {
protected:
    int raidPoints;
    int tacklePoints;
public:
    PlayerStats(int r = 0, int t = 0) : raidPoints(r), tacklePoints(t) {}
    void displayStats() {
        cout << "Raid Points: " << raidPoints << "\nTackle Points: " << tacklePoints << endl;
    }
};

class KabaddiMulti : public PlayerInfo, public PlayerStats {
public:
    KabaddiMulti(string n, string p, int r, int t)
        : PlayerInfo(n, p), PlayerStats(r, t) {}
    void display() {
        cout << "\nKabaddi Player Info\n";
        displayInfo();
        displayStats();
        cout << "Total Points: " << (raidPoints + tacklePoints) << endl;
    }
};

int main() {
    // KabaddiStats
    KabaddiStats ks1("Rahul", 24, "Raider", 18, 6);
    KabaddiStats ks2("Amit", 26, "Defender", 7, 15);
    ks1.displayStats();
    ks2.displayStats();

    // Friend function
    PlayerFriend pf("Pawan Shehrawat", 45, 30);
    Team t("Bengaluru Bulls", 7);
    displayPlayerStats(pf, t);

    // Static members
    KabaddiPlayerStatic::showTotalPlayers();
    KabaddiPlayerStatic p1("Pawan Shehrawat", "Raider", 250);
    KabaddiPlayerStatic p2("Mahendar Singh", "Defender", 180);
    p1.display();
    p2.display();
    KabaddiPlayerStatic::showTotalPlayers();

    // Operator overloading
    KabaddiPlayerOp op1("Pardeep Narwal", 5);
    cout << "\nOriginal: ";
    op1.display();
    ++op1;
    cout << "After successful raid (++): ";
    op1.display();
    KabaddiPlayerOp op2 = -op1;
    cout << "Penalty case (-): ";
    op2.display();
    KabaddiPlayerOp team = op1 + op2;
    cout << "Combined Performance: ";
    team.display();

    // Function overloading
    KabaddiMatch match;
    match.scoreRaid();
    match.scoreRaid(2);
    match.scoreRaid("Pardeep Narwal", 3);

    // Multiple inheritance
    KabaddiMulti km1("Rahul", "Raider", 15, 5);
    KabaddiMulti km2("Amit", "Defender", 8, 12);
    km1.display();
    km2.display();

    return 0;
}
