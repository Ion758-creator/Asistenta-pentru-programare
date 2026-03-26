#include <iostream>
#include <fstream>
#include <cstring>

using namespace std;

class Bilet {
protected:
    char numar[20];
    int oraStart, minStart, oraStop, minStop;

public:
    Bilet(const char n[], int os, int ms, int oe, int me) {
        strcpy(numar, n);
        oraStart = os; minStart = ms;
        oraStop = oe; minStop = me;
    }

    int calculeazaDurata() const {
        int start = oraStart * 60 + minStart;
        int stop = oraStop * 60 + minStop;
        if (stop < start) stop += 24 * 60;
        return stop - start;
    }

    virtual float calculeazaCost() const { return 0; }
    virtual void afisare() const { cout << "Bilet: " << numar; }
    virtual ~Bilet() {}
};

class BiletStandard : public Bilet {
public:
    using Bilet::Bilet;

    float calculeazaCost() const override {
        return calculeazaDurata() / 60.0f * 2;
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

    float calculeazaCost() const override {
        return calculeazaDurata() / 60.0f * 1;
    }

    void afisare() const override {
        cout << "Tip: Reducere | Nr: " << numar;
    }
};

class BiletTuristic : public Bilet {
public:
    using Bilet::Bilet;

    float calculeazaCost() const override { return 10; }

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

    Bilet* bilete[100];
    int n = 0;
    char tip[30], numar[20], start[10], stop[10];

    while (f >> tip >> numar >> start >> stop && n < 100) {
        int os, ms, oe, me;
        sscanf(start, "%d:%d", &os, &ms);
        sscanf(stop, "%d:%d", &oe, &me);

        if (strcmp(tip, "BiletStandard") == 0) bilete[n] = new BiletStandard(numar, os, ms, oe, me);
        else if (strcmp(tip, "Abonament") == 0) bilete[n] = new Abonament(numar, os, ms, oe, me);
        else if (strcmp(tip, "BiletReducere") == 0) bilete[n] = new BiletReducere(numar, os, ms, oe, me);
        else if (strcmp(tip, "BiletTuristic") == 0) bilete[n] = new BiletTuristic(numar, os, ms, oe, me);
        else continue;

        n++;
    }

    for (int i = 0; i < n; i++) {
        bilete[i]->afisare();
        cout << " | Durata: " << bilete[i]->calculeazaDurata() << " min";
        cout << " | Cost: " << bilete[i]->calculeazaCost() << " lei\n";
        delete bilete[i];
    }

    return 0;
}