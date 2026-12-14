#include <iostream>
#include <string>

using namespace std;

enum Modalita { OFF, ECO, TOUR, TURBO };

class Batteria {
private:
    double carica; // in Wh

public:
    Batteria(double capacita) {
        carica = capacita;
    }

    void consuma(double watt, double secondi) {
        double energia = watt * (secondi / 3600.0);
        carica = carica - energia;
        if (carica < 0) {
            carica = 0;
        }
    }

    double getCarica() {
        return carica;
    }

    bool scarica() {
        return carica <= 0;
    }
};

class Sensori {
private:
    double potenzaPedali;
    double velocita;

public:
    Sensori() {
        potenzaPedali = 0;
        velocita = 0;
    }

    void setDati(double watt, double vel) {
        potenzaPedali = watt;
        velocita = vel;
    }

    double getPotenzaPedali() {
        return potenzaPedali;
    }

    double getVelocita() {
        return velocita;
    }
};

class Centralina {
private:
    Batteria& bat;
    Sensori& sens;
    Modalita mod;

public:
    Centralina(Batteria& b, Sensori& s) : bat(b), sens(s) {
        mod = ECO;
    }

    void cambiaModalita(Modalita nuovaMod) {
        mod = nuovaMod;
    }

    double calcolaMotore(double secondi) {
        if (bat.scarica() || mod == OFF || sens.getVelocita() >= 25.0) {
            return 0.0;
        }

        double perc = 0.0;
        if (mod == ECO) perc = 0.5;
        else if (mod == TOUR) perc = 1.0;
        else if (mod == TURBO) perc = 2.0;

        double pMotore = sens.getPotenzaPedali() * perc;

        // limite massimo 250W
        if (pMotore > 250.0) {
            pMotore = 250.0;
        }

        bat.consuma(pMotore, secondi);
        return pMotore;
    }
};

int main() {
    Batteria b(625.0);
    Sensori s;
    Centralina c(b, s);

    cout << "Test simulazione e-bike" << endl;

    // tratto in pianura (20 minuti)
    c.cambiaModalita(ECO);
    s.setDati(95.0, 19.5);
    double m1 = c.calcolaMotore(1200);
    cout << "Tratto 1 (ECO) -> Motore: " << m1 << " W - Batteria rimasta: " << b.getCarica() << " Wh" << endl;

    // tratto in salita (15 minuti)
    c.cambiaModalita(TURBO);
    s.setDati(140.0, 13.0);
    double m2 = c.calcolaMotore(900);
    cout << "Tratto 2 (TURBO) -> Motore: " << m2 << " W - Batteria rimasta: " << b.getCarica() << " Wh" << endl;

    // discesa veloce sopra i 25 km/h (5 minuti)
    s.setDati(80.0, 28.0);
    double m3 = c.calcolaMotore(300);
    cout << "Tratto 3 (Discesa) -> Motore: " << m3 << " W - Batteria rimasta: " << b.getCarica() << " Wh" << endl;

    return 0;
}
