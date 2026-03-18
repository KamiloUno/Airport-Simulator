#ifndef lotnisko_h
#define lotnisko_h

#include <iostream>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <string>
#include <sstream>
#include <limits>
#include <map>
#include <type_traits>

using namespace std;

template<typename T>
class Struktura {
public:
    T data;
    Struktura* next;

    Struktura(T data);
};

template<typename T>
class List {
public:
    Struktura<T>* head;
    Struktura<T>* tail;

    List();
    ~List();

    void add(const T& data);
    bool remove(const T& data);
    Struktura<T>* find(const T& data) const;
    void clear();
    bool isEmpty() const;
    Struktura<T>* getHead() const;
};

class Samolot {
public:
    int wielkosc;
    string typ;

    Samolot(int size = 0, string type = "");
    static Samolot generujSamolot();
    bool operator==(const Samolot& other) const;
    friend ostream& operator<<(ostream& os, const Samolot& plane);
    Samolot operator+(const Samolot& other) const;
};

class Pas {
public:
    int rozmiar;
    int zajety;
    List<Samolot> wyladowaneSamoloty;

    Pas(int size);
    bool moznaLadowac(const Samolot& plane) const;
    void ladowanie(const Samolot& plane);
    void wolneMiejsce(int size);
    int getWolne() const;
    int getOblozenie() const;
    void wypiszOblozenie() const;
    Samolot ostatniLadujacy() const;

    bool operator==(const Pas& other) const;
};
    class Event {
    public:
        virtual void wykonaj(List<Pas>& runways, map<int, int>& blockedRunways) = 0;
        virtual string wypisz() const = 0;
        virtual ~Event() = default;
    };

    class BlokadaTechniczna : public Event {
    public:
        int indeksPasa;
        int pozTury;

        BlokadaTechniczna(int runwayCount);
        void wykonaj(List<Pas>& runways, map<int, int>& blockedRunways) override;
        string wypisz() const override;
    };

    class Ladowanie : public Event {
    public:
        Samolot samolot;
        int nrPasa;

        Ladowanie(const Samolot& plane);
        void wykonaj(List<Pas>& runways, map<int, int>& blockedRunways) override;
        string wypisz() const override;
    };

    class Odlot : public Event {
    public:
        int nrPasa;
        Samolot samolot;

        Odlot(int runwayIndex, const Samolot& plane);
        void wykonaj(List<Pas>& runways, map<int, int>& blockedRunways) override;
        string wypisz() const override;
    };

    class Pogoda {
    public:
        virtual void efekt(List<Pas>& runways) = 0;
        virtual string wypisz() const = 0;
        virtual ~Pogoda() = default;
    };

    class Burza : public Pogoda {
    public:
        void efekt(List<Pas>& runways) override;
        string wypisz() const override;
    };

    class Deszcz : public Pogoda {
    public:
        void efekt(List<Pas>& runways) override;
        string wypisz() const override;
    };

    class Bezchmurna : public Pogoda {
    public:
        void efekt(List<Pas>& runways) override;
        string wypisz() const override;
    };

    class Symulacja {
        List<Pas> pasy;
        List<Event*> eventy;
        map<int, int> zablokowanePasy;
        Pogoda* obecnaPogoda;
        bool randEvent;
        int czas;
        int liczbaTurSymulacji;
        string log;
        int iloscPas;

    public:
        Symulacja(int runwayCount, int runwaySize, bool randomEvents, int liczbaTurSymulacji);
        ~Symulacja();

        void dodajEvent(Event* event);
        void wykonajEventy();
        void wypiszStatus() const;
        void zapiszLog(const string& filename) const;
        List<int> getOblozonePasy() const;
        void usunWyladowany(int runwayIndex, const Samolot& plane);
        void symuluj();
        void clearConsole();
        void naglowek() const;
    };

    bool wprowadzLiczbePasow(int& liczbaPasow);
    bool wprowadzWielkoscPasow(int& wielkoscPasow);
    bool wprowadzWystepowanieEventow(int& randEvents);
    bool wprowadzLiczbeTur(int& liczbaTur);
    Symulacja reczneWprowadzanie();
    Symulacja wprowadzanieZpliku(const string& plik);
    void czyszczenie();
    void naglowek();
    Symulacja wybierzOpcje();

#endif