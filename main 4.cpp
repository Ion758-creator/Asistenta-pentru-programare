#include <iostream>
#include <fstream>
#include <cstring>
#include <vector>
using namespace std;

class IBilet {
public:
    virtual int calculeazaDurata() const = 0;
    virtual double calculeazaCost() const = 0;
    virtual void afisare() const = 0;
    virtual ~IBilet() {}
};

class Bilet : public IBilet {
protected:
    char numar[20];
    int oraStart, minStart, oraStop, minStop;

public:
    Bilet(const char n[], int os, int ms, int oe, int me) {
        strcpy(numar, n);
        oraStart = os;
        minStart = ms;
        oraStop = oe;
        minStop = me;
    }

    int calculeazaDurata() const override {
        int start = oraStart * 60 + minStart;
        int stop = oraStop * 60 + minStop;
        if (stop < start) stop += 24 * 60;
        return stop - start;
    }

    virtual double calculeazaCost() const override {
        return 0;
    }

    virtual void afisare() const override {
        cout << "Bilet: " << numar;
    }

    virtual ~Bilet() {}
};

class BiletStandard : public Bilet {
public:
    using Bilet::Bilet;
    double calculeazaCost() const override {
        return calculeazaDurata() / 60.0 * 2;
    }
    void afisare() const override {
        cout << "Tip: Standard | Nr: " << numar;
    }
};

class Abonament : public Bilet {
public:
    using Bilet::Bilet;
    void afisare() const override {
        cout << "Tip: Abonament | Nr: " << numar;
    }
};

class BiletReducere : public Bilet {
public:
    using Bilet::Bilet;
    double calculeazaCost() const override {
        return calculeazaDurata() / 60.0 * 1;
    }
    void afisare() const override {
        cout << "Tip: Reducere | Nr: " << numar;
    }
};

class BiletTuristic : public Bilet {
public:
    using Bilet::Bilet;
    double calculeazaCost() const override {
        return 10;
    }
    void afisare() const override {
        cout << "Tip: Turistic | Nr: " << numar;
    }
};

int main() {
    ifstream f("bilete.txt");
    if (!f) {
        cerr << "Eroare la deschiderea fisierului!\n";
        return 1;
    }

    vector<IBilet*> bilete;
    char tip[30], numar[20], start[10], stop[10];

    while (f >> tip >> numar >> start >> stop && bilete.size() < 100) {
        int os, ms, oe, me;
        sscanf(start, "%d:%d", &os, &ms);
        sscanf(stop, "%d:%d", &oe, &me);

        if (strcmp(tip, "BiletStandard") == 0)
            bilete.push_back(new BiletStandard(numar, os, ms, oe, me));
        else if (strcmp(tip, "Abonament") == 0)
            bilete.push_back(new Abonament(numar, os, ms, oe, me));
        else if (strcmp(tip, "BiletReducere") == 0)
            bilete.push_back(new BiletReducere(numar, os, ms, oe, me));
        else if (strcmp(tip, "BiletTuristic") == 0)
            bilete.push_back(new BiletTuristic(numar, os, ms, oe, me));
    }

    for (auto b : bilete) {
        b->afisare();
        cout << " | Durata: " << b->calculeazaDurata() << " min";
        cout << " | Cost: " << b->calculeazaCost() << " lei\n";
        delete b;
    }

    return 0;
}