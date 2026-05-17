/*
Autor: Igor Ziółkowski
*/

#include <iostream>
#include <string>
#include <vector>

using namespace std;

class IPrzelaczalne {
public:
    virtual void wlacz() = 0;
    virtual void wylacz() = 0;
    virtual ~IPrzelaczalne() {}
};

class IRegulowalne {
public:
    virtual void ustawWartosc(double wartosc) = 0;
    virtual ~IRegulowalne() {}
};

class Urzadzenie {
protected:
    string idUrzadzenia;
    string nazwaPrzyjazna;
    string lokalizacja;
    bool status;

public:
    Urzadzenie(string id, string nazwa, string lok) {
        idUrzadzenia = id;
        nazwaPrzyjazna = nazwa;
        lokalizacja = lok;
        status = false;
    }

    virtual ~Urzadzenie() {}

    string pobierzId() {
        return idUrzadzenia;
    }

    bool pobierzStatus() {
        return status;
    }

    void zmienStatus(bool nowyStatus) {
        status = nowyStatus;
    }

    virtual string pobierzSzczegolowyOpis() = 0;
};

class Lampa : public Urzadzenie, public IPrzelaczalne, public IRegulowalne {
private:
    int poziomJasnosci;

public:
    Lampa(string id, string nazwa, string lok, int jasnosc)
        : Urzadzenie(id, nazwa, lok) {
        poziomJasnosci = jasnosc;
    }

    void wlacz() override {
        status = true;
    }

    void wylacz() override {
        status = false;
    }

    void ustawWartosc(double wartosc) override {
        if (wartosc < 0) wartosc = 0;
        if (wartosc > 100) wartosc = 100;

        poziomJasnosci = wartosc;
    }

    string pobierzSzczegolowyOpis() override {
        return "Lampa | ID: " + idUrzadzenia +
               " | Nazwa: " + nazwaPrzyjazna +
               " | Lokalizacja: " + lokalizacja +
               " | Status: " + (status ? "wlaczona" : "wylaczona") +
               " | Jasnosc: " + to_string(poziomJasnosci) + "%";
    }
};

class Termostat : public Urzadzenie, public IRegulowalne {
private:
    double temperatura;

public:
    Termostat(string id, string nazwa, string lok, double temp)
        : Urzadzenie(id, nazwa, lok) {
        temperatura = temp;
        status = true;
    }

    void ustawWartosc(double wartosc) override {
        temperatura = wartosc;
    }

    string pobierzSzczegolowyOpis() override {
        return "Termostat | ID: " + idUrzadzenia +
               " | Nazwa: " + nazwaPrzyjazna +
               " | Lokalizacja: " + lokalizacja +
               " | Status: " + (status ? "aktywny" : "nieaktywny") +
               " | Temperatura: " + to_string(temperatura) + " C";
    }
};

class CzujnikRuchu : public Urzadzenie {
private:
    bool wykrytoRuch;

public:
    CzujnikRuchu(string id, string nazwa, string lok)
        : Urzadzenie(id, nazwa, lok) {
        wykrytoRuch = false;
        status = true;
    }

    void ustawRuch(bool ruch) {
        wykrytoRuch = ruch;
    }

    string pobierzSzczegolowyOpis() override {
        return "Czujnik ruchu | ID: " + idUrzadzenia +
               " | Nazwa: " + nazwaPrzyjazna +
               " | Lokalizacja: " + lokalizacja +
               " | Status: " + (status ? "aktywny" : "nieaktywny") +
               " | Ruch: " + (wykrytoRuch ? "wykryto" : "brak");
    }
};

class InteligentnyDom {
private:
    string nazwaDomu;
    vector<Urzadzenie*> listaUrzadzen;

public:
    InteligentnyDom(string nazwa) {
        nazwaDomu = nazwa;
    }

    ~InteligentnyDom() {
        for (Urzadzenie* u : listaUrzadzen) {
            delete u;
        }
    }

    void dodajUrzadzenie(Urzadzenie* urzadzenie) {
        listaUrzadzen.push_back(urzadzenie);
    }

    Urzadzenie* znajdzUrzadzenie(string id) {
        for (Urzadzenie* u : listaUrzadzen) {
            if (u->pobierzId() == id) {
                return u;
            }
        }

        return nullptr;
    }

    void usunUrzadzenie(string id) {
        for (size_t i = 0; i < listaUrzadzen.size(); i++) {
            if (listaUrzadzen[i]->pobierzId() == id) {
                delete listaUrzadzen[i];
                listaUrzadzen.erase(listaUrzadzen.begin() + i);
                cout << "Usunieto urzadzenie o ID: " << id << endl;
                return;
            }
        }

        cout << "Nie znaleziono urzadzenia o ID: " << id << endl;
    }

    void wyswietlStatusWszystkichUrzadzen() {
        cout << "\n=== Status urzadzen w domu: " << nazwaDomu << " ===" << endl;

        for (Urzadzenie* u : listaUrzadzen) {
            cout << u->pobierzSzczegolowyOpis() << endl;
        }
    }

    void wlaczWszystkiePrzelaczalne() {
        cout << "\nWlaczanie wszystkich urzadzen przelaczalnych..." << endl;

        for (Urzadzenie* u : listaUrzadzen) {
            IPrzelaczalne* p = dynamic_cast<IPrzelaczalne*>(u);

            if (p != nullptr) {
                p->wlacz();
            }
        }
    }

    void zarzadzajUrzadzeniem(string id) {
        Urzadzenie* u = znajdzUrzadzenie(id);

        if (u == nullptr) {
            cout << "Nie znaleziono urzadzenia." << endl;
            return;
        }

        cout << "Znaleziono urzadzenie:" << endl;
        cout << u->pobierzSzczegolowyOpis() << endl;
    }
};

int main() {
    InteligentnyDom dom("Dom");

    dom.dodajUrzadzenie(new Lampa("1", "Lampa salon", "Salon", 0));
    dom.dodajUrzadzenie(new Lampa("2", "Lampa biurko", "Pokoj", 0));
    dom.dodajUrzadzenie(new Termostat("3", "Termostat glowny", "Korytarz", 21.5));
    dom.dodajUrzadzenie(new CzujnikRuchu("4", "Czujnik wejscie", "Przedpokoj"));

    dom.wyswietlStatusWszystkichUrzadzen();

    dom.wlaczWszystkiePrzelaczalne();

    Urzadzenie* lampa = dom.znajdzUrzadzenie("1");
    IRegulowalne* regulowanaLampa = dynamic_cast<IRegulowalne*>(lampa);

    if (regulowanaLampa != nullptr) {
        regulowanaLampa->ustawWartosc(95);
    }

    Urzadzenie* termostat = dom.znajdzUrzadzenie("3");
    IRegulowalne* regulowanyTermostat = dynamic_cast<IRegulowalne*>(termostat);

    if (regulowanyTermostat != nullptr) {
        regulowanyTermostat->ustawWartosc(23.0);
    }

    dom.zarzadzajUrzadzeniem("1");

    dom.wyswietlStatusWszystkichUrzadzen();

    dom.usunUrzadzenie("2");

    dom.wyswietlStatusWszystkichUrzadzen();

    return 0;
}