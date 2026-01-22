#include <iostream>
#include <string>
using namespace std;

class ProgramareMoto {
private:
    int idProgramare;
    string numeClient;
    string modelMotocicleta;
    string tipServiciu;
    int durataOre;
    double pretPeOra;

public:
    ProgramareMoto() {
        idProgramare = 0;
        numeClient = "Necunoscut";
        modelMotocicleta = "Necunoscut";
        tipServiciu = "Revizie generala";
        durataOre = 1;
        pretPeOra = 150;
    }

    ProgramareMoto(int id, string nume, string model, string serviciu, int ore, double pret) {
        idProgramare = id;
        numeClient = nume;
        modelMotocicleta = model;
        tipServiciu = serviciu;
        durataOre = ore;
        pretPeOra = pret;
    }

    ProgramareMoto(const ProgramareMoto& p) {
        idProgramare = p.idProgramare;
        numeClient = p.numeClient;
        modelMotocicleta = p.modelMotocicleta;
        tipServiciu = p.tipServiciu;
        durataOre = p.durataOre;
        pretPeOra = p.pretPeOra;
    }

    ~ProgramareMoto() {
        cout << "Programarea a fost stearsa." << endl;
    }

    double calculCost() {
        return durataOre * pretPeOra;
    }

    void prelungireServiciu(int ore) {
        durataOre += ore;
    }

    void schimbareServiciu(string serviciuNou) {
        tipServiciu = serviciuNou;
    }

    void afisareProgramare() {
        cout << "ID Programare: " << idProgramare << endl;
        cout << "Client: " << numeClient << endl;
        cout << "Motocicleta: " << modelMotocicleta << endl;
        cout << "Serviciu: " << tipServiciu << endl;
        cout << "Durata (ore): " << durataOre << endl;
        cout << "Pret/ora: " << pretPeOra << endl;
        cout << "Cost total: " << calculCost() << endl;
    }

    double getCostTotal() {
        return calculCost();
    }
};

int main() {
    ProgramareMoto p1;
    ProgramareMoto p2(1, "Ion Popescu", "Yamaha R1", "Schimb ulei + filtre", 2, 200);

    p1.afisareProgramare();
    cout << endl;

    ProgramareMoto p3(2, "Andrei Ionescu", "Kawasaki Ninja 650", "Schimb placute frana", 3, 180);


   p3.afisareProgramare();
cout << endl;

    cout << "Dupa prelungire:" << endl;
    p2.afisareProgramare();

    return 0;
}
