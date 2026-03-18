#include "lotnisko.h"

template<typename T>
Struktura<T>::Struktura(T data) : data(data), next(nullptr) {}

template<typename T>
List<T>::List() : head(nullptr), tail(nullptr) {}

template<typename T>
List<T>::~List() {
    clear();
}

template<typename T>
void List<T>::add(const T& data) {
    Struktura<T>* newNode = new Struktura<T>(data);
    if (tail) {
        tail->next = newNode;
    }
    else {
        head = newNode;
    }
    tail = newNode;
}

template<typename T>
bool List<T>::remove(const T& data) {
    Struktura<T>* current = head;
    Struktura<T>* prev = nullptr;

    while (current) {
        if (current->data == data) {
            if (prev) {
                prev->next = current->next;
            }
            else {
                head = current->next;
            }
            if (current == tail) {
                tail = prev;
            }
            delete current;
            return true;
        }
        prev = current;
        current = current->next;
    }
    return false;
}

template<typename T>
Struktura<T>* List<T>::find(const T& data) const {
    Struktura<T>* current = head;
    while (current) {
        if (current->data == data) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

template<typename T>
void List<T>::clear() {
    Struktura<T>* current = head;
    while (current) {
        Struktura<T>* toDelete = current;
        current = current->next;
        delete toDelete;
    }
    head = tail = nullptr;
}

template<typename T>
bool List<T>::isEmpty() const {
    return head == nullptr;
}

template<typename T>
Struktura<T>* List<T>::getHead() const {
    return head;
}

template class List<int>;
template class List<Samolot>;
template class List<Pas>;

template class Struktura<int>;
template class Struktura<Samolot>;
template class Struktura<Pas>;

// Konstruktor klasy Samolot inicjalizuje obiekt o podanym rozmiarze i typie
Samolot::Samolot(int size, string type) : wielkosc(size), typ(type) {}

// Generuje losowy obiekt Samolot
Samolot Samolot::generujSamolot() {
    int randTyp = rand() % 3;
    int wielkosc;
    string typ;

    if (randTyp == 0) {
        wielkosc = 15 + rand() % 16; // 15 to 30
        typ = "Maly";
    }
    else if (randTyp == 1) {
        wielkosc = 30 + rand() % 21; // 30 to 50
        typ = "Sredni";
    }
    else {
        wielkosc = 50 + rand() % 21; // 50 to 70
        typ = "Duzy";
    }

    return Samolot(wielkosc, typ);
}

// Porównuje dwa obiekty Samolot pod wzglêdem wielkoœci i typu
bool Samolot::operator==(const Samolot& other) const {
    return wielkosc == other.wielkosc && typ == other.typ;
}

// Przeci¹¿enie operatora << do wypisywania obiektu Samolot
ostream& operator<<(ostream& os, const Samolot& plane) {
    os << "Samolot(typ: " << plane.typ << ", wielkosc: " << plane.wielkosc << ")";
    return os;
}

// Przeci¹¿enie operatora + do dodawania rozmiarów dwóch obiektów Samolot
Samolot Samolot::operator+(const Samolot& other) const {
    return Samolot(wielkosc + other.wielkosc, typ);
}

// Konstruktor klasy Pas inicjalizuje pas startowy o podanym rozmiarze
Pas::Pas(int size) : rozmiar(size), zajety(0) {}

// Sprawdza, czy samolot mo¿e wyl¹dowaæ na pasie
bool Pas::moznaLadowac(const Samolot& plane) const {
    return zajety + plane.wielkosc <= rozmiar;
}

// L¹duje samolot na pasie, jeœli jest wystarczaj¹co du¿o miejsca
void Pas::ladowanie(const Samolot& plane) {
    if (moznaLadowac(plane)) {
        zajety += plane.wielkosc;
        if (zajety > rozmiar) {
            zajety = rozmiar;
        }
        wyladowaneSamoloty.add(plane);
    }
}

// Zwolnienie miejsca na pasie
void Pas::wolneMiejsce(int size) {
    zajety -= size;
    if (zajety < 0) zajety = 0;
}

// Zwraca iloœæ wolnego miejsca na pasie
int Pas::getWolne() const {
    return rozmiar - zajety;
}

// Zwraca obecne obci¹¿enie pasa
int Pas::getOblozenie() const {
    return zajety;
}

// Wypisuje obecne obci¹¿enie pasa w formie graficznej
void Pas::wypiszOblozenie() const {
    int procent = static_cast<int>(static_cast<double>(zajety) / rozmiar * 100);
    if (procent > 100) {
        procent = 100;
    }
    int rownaSie = procent / 2;
    int myslnik = 50 - rownaSie;
    cout << "Oblozenie pasa " << procent << "%" << endl;
    cout << string(rownaSie, '=') << string(myslnik, '-') << endl;
}
bool Pas::operator==(const Pas& other) const {
    return rozmiar == other.rozmiar && zajety == other.zajety && wyladowaneSamoloty.find(Samolot(0, "")) == other.wyladowaneSamoloty.find(Samolot(0, ""));
}
// Zwraca ostatni wyl¹dowany samolot
Samolot Pas::ostatniLadujacy() const {
    Struktura<Samolot>* obecny = wyladowaneSamoloty.head;
    Samolot lastPlane;
    while (obecny) {
        lastPlane = obecny->data;
        obecny = obecny->next;
    }
    return lastPlane;
}

// Konstruktor klasy BlokadaTechniczna inicjalizuje blokadê techniczn¹ dla losowego pasa startowego
BlokadaTechniczna::BlokadaTechniczna(int runwayCount) : indeksPasa(-1), pozTury(0) {
    indeksPasa = rand() % runwayCount;
    pozTury = 1 + rand() % 5;
}

// Wykonuje blokadê techniczn¹ na pasie
void BlokadaTechniczna::wykonaj(List<Pas>& runways, map<int, int>& blockedRunways) {
    if (blockedRunways.find(indeksPasa) == blockedRunways.end()) {
        blockedRunways[indeksPasa] = pozTury;
    }
}

// Zwraca opis blokady technicznej
string BlokadaTechniczna::wypisz() const {
    stringstream ss;
    ss << "Prace techniczne na pasie! Pas " << indeksPasa + 1 << " zablokowany na " << pozTury << " tur(y).";
    return ss.str();
}

// Konstruktor klasy Ladowanie inicjalizuje zdarzenie l¹dowania dla danego samolotu
Ladowanie::Ladowanie(const Samolot& plane) : samolot(plane), nrPasa(-1) {}

// Wykonuje l¹dowanie samolotu na dostêpnym pasie
void Ladowanie::wykonaj(List<Pas>& runways, map<int, int>& blockedRunways) {
    Struktura<Pas>* obecny = runways.head;
    int indeks = 0;
    while (obecny) {
        if (obecny->data.moznaLadowac(samolot) && blockedRunways.find(indeks) == blockedRunways.end()) {
            obecny->data.ladowanie(samolot);
            nrPasa = indeks + 1;
            break;
        }
        obecny = obecny->next;
        ++indeks;
    }
}

// Zwraca opis l¹dowania samolotu
string Ladowanie::wypisz() const {
    stringstream ss;
    if (nrPasa != -1) {
        ss << samolot.typ << " samolot" << " (" << samolot.wielkosc << " jednostek) wyladowal na pasie " << nrPasa << ".";
    }
    else {
        ss << samolot.typ << " samolot" << " (" << samolot.wielkosc << " jednostek) nie mogl wyladowac - brak miejsca.";
    }
    return ss.str();
}

// Konstruktor klasy Odlot inicjalizuje zdarzenie odlotu dla danego samolotu z okreœlonego pasa
Odlot::Odlot(int runwayIndex, const Samolot& plane) : nrPasa(runwayIndex), samolot(plane) {}

// Wykonuje odlot samolotu z pasa
void Odlot::wykonaj(List<Pas>& runways, map<int, int>& blockedRunways) {
    if (blockedRunways.find(nrPasa) != blockedRunways.end()) {
        return;
    }

    Struktura<Pas>* obecny = runways.head;
    int indeks = 0;
    while (obecny) {
        if (indeks == nrPasa) {
            obecny->data.wolneMiejsce(samolot.wielkosc);
            obecny->data.wyladowaneSamoloty.remove(samolot);
            break;
        }
        obecny = obecny->next;
        ++indeks;
    }
}

// Zwraca opis odlotu samolotu
string Odlot::wypisz() const {
    return samolot.typ + " samolot" + " (" + to_string(samolot.wielkosc) + " jednostek) odlatuje z pasa " + to_string(nrPasa + 1) + ".";
}

// Zmniejsza rozmiar pasów o 30% podczas burzy
void Burza::efekt(List<Pas>& runways) {
    Struktura<Pas>* obecny = runways.head;
    while (obecny) {
        obecny->data.rozmiar -= obecny->data.rozmiar * 0.3;
        if (obecny->data.rozmiar < obecny->data.zajety) {
            obecny->data.zajety = obecny->data.rozmiar;
        }
        obecny = obecny->next;
    }
}

// Zwraca opis efektu burzy
string Burza::wypisz() const {
    return "Burza: Zmniejszenie rozmiaru pasow o 30%";
}

// Zwiêksza zajêtoœæ pasów o 10% podczas deszczu
void Deszcz::efekt(List<Pas>& runways) {
    Struktura<Pas>* obecny = runways.head;
    while (obecny) {
        obecny->data.zajety += obecny->data.zajety * 0.1;
        if (obecny->data.zajety > obecny->data.rozmiar) {
            obecny->data.zajety = obecny->data.rozmiar;
        }
        obecny = obecny->next;
    }
}

// Zwraca opis efektu deszczu
string Deszcz::wypisz() const {
    return "Deszcz: Zwiekszenie zajetosci pasow o 10% z powodu opoznien";
}

// Bezchmurna pogoda nie ma wp³ywu na pasy
void Bezchmurna::efekt(List<Pas>& runways) {}

// Zwraca opis efektu bezchmurnej pogody
string Bezchmurna::wypisz() const {
    return "Bez opadow: Brak wplywu na pasy";
}

// Konstruktor klasy Symulacja inicjalizuje symulacjê lotniska z podan¹ liczb¹ pasów, rozmiarem pasów, zdarzeniami losowymi i liczb¹ tur
Symulacja::Symulacja(int runwayCount, int runwaySize, bool randomEvents, int liczbaTurSymulacji)
    : iloscPas(runwayCount), randEvent(randomEvents), czas(0), liczbaTurSymulacji(liczbaTurSymulacji) {
    for (int i = 0; i < runwayCount; ++i) {
        pasy.add(Pas(runwaySize));
    }
    obecnaPogoda = new Bezchmurna();
}

// Destruktor klasy Symulacja usuwa wszystkie zdarzenia i obecn¹ pogodê
Symulacja::~Symulacja() {
    Struktura<Event*>* obecny = eventy.head;
    while (obecny) {
        delete obecny->data;
        obecny = obecny->next;
    }
    delete obecnaPogoda;
}

// Dodaje nowe zdarzenie do symulacji
void Symulacja::dodajEvent(Event* event) {
    eventy.add(event);
}

// Wykonuje wszystkie zdarzenia w bie¿¹cej turze
void Symulacja::wykonajEventy() {
    obecnaPogoda->efekt(pasy);

    Struktura<Event*>* obecny = eventy.head;
    while (obecny) {
        obecny->data->wykonaj(pasy, zablokowanePasy);
        string opis = obecny->data->wypisz();
        if (!opis.empty()) {
            cout << opis << endl;
            log += opis + "\n";
        }
        obecny = obecny->next;
    }
    eventy.clear();

    for (auto it = zablokowanePasy.begin(); it != zablokowanePasy.end(); ) {
        if (--it->second <= 0) {
            it = zablokowanePasy.erase(it);
        }
        else {
            ++it;
        }
    }
}

// Wypisuje status wszystkich pasów w symulacji
void Symulacja::wypiszStatus() const {
    cout << "Tura: " << czas + 1 << endl;
    cout << "Aktualna pogoda: " << obecnaPogoda->wypisz() << endl;
    Struktura<Pas>* obecny = pasy.head;
    int indeks = 0;
    while (obecny) {
        cout << endl;
        cout << "                      PAS " << indeks + 1 << endl;
        obecny->data.wypiszOblozenie();
        obecny = obecny->next;
        ++indeks;
    }
    cout << endl;
}

// Zapisuje log symulacji do pliku
void Symulacja::zapiszLog(const string& filename) const {
    ofstream plik(filename);
    if (plik.is_open()) {
        plik << log;
        plik.close();
    }
    else {
        cout << "Nie mozna otworzyc pliku do odczytu" << endl;
    }
}

// Zwraca listê pasów, które s¹ obci¹¿one
List<int> Symulacja::getOblozonePasy() const {
    List<int> wynik;
    Struktura<Pas>* obecny = pasy.head;
    int indeks = 0;
    while (obecny) {
        if (obecny->data.getOblozenie() > 0) {
            wynik.add(indeks);
        }
        obecny = obecny->next;
        ++indeks;
    }
    return wynik;
}

// Usuwa wyl¹dowany samolot z danego pasa
void Symulacja::usunWyladowany(int runwayIndex, const Samolot& plane) {
    Struktura<Pas>* obecny = pasy.head;
    int indeks = 0;
    while (obecny) {
        if (indeks == runwayIndex) {
            obecny->data.wyladowaneSamoloty.remove(plane);
            break;
        }
        obecny = obecny->next;
        ++indeks;
    }
}

// Symuluje dzia³anie lotniska przez okreœlon¹ liczbê tur
void Symulacja::symuluj() {
    while (czas < liczbaTurSymulacji) {
        clearConsole();

        if (randEvent) {
            int szansa = rand() % 100;
            delete obecnaPogoda;
            if (szansa < 75) {
                obecnaPogoda = new Bezchmurna();
            }
            else if (szansa < 90) {
                obecnaPogoda = new Deszcz();
            }
            else {
                obecnaPogoda = new Burza();
            }
        }
        else {
            delete obecnaPogoda;
            obecnaPogoda = new Bezchmurna();
        }

        if (randEvent) {
            int eventTyp = rand() % 10;
            if (eventTyp < 7) {
                Samolot plane = Samolot::generujSamolot();
                dodajEvent(new Ladowanie(plane));
            }
            else if (eventTyp < 9) {
                List<int> zajetePasy = getOblozonePasy();
                Struktura<int>* obecny = zajetePasy.head;
                while (obecny) {
                    Struktura<Pas>* Nodepas = pasy.head;
                    int indeks = 0;
                    while (Nodepas) {
                        if (indeks == obecny->data) {
                            if (Nodepas->data.ostatniLadujacy().wielkosc > 0) {
                                dodajEvent(new Odlot(indeks, Nodepas->data.ostatniLadujacy()));
                                break;
                            }
                        }
                        Nodepas = Nodepas->next;
                        ++indeks;
                    }
                    obecny = obecny->next;
                }
            }
            else {
                dodajEvent(new BlokadaTechniczna(iloscPas));
            }
        }
        else {
            if (rand() % 2 == 0) {
                Samolot samolot = Samolot::generujSamolot();
                dodajEvent(new Ladowanie(samolot));
            }
            else {
                List<int> zajetePasy = getOblozonePasy();
                Struktura<int>* obecny = zajetePasy.head;
                while (obecny) {
                    Struktura<Pas>* Nodepas = pasy.head;
                    int indeks = 0;
                    while (Nodepas) {
                        if (indeks == obecny->data) {
                            if (Nodepas->data.ostatniLadujacy().wielkosc > 0) {
                                dodajEvent(new Odlot(indeks, Nodepas->data.ostatniLadujacy()));
                                break;
                            }
                        }
                        Nodepas = Nodepas->next;
                        ++indeks;
                    }
                    obecny = obecny->next;
                }
            }
        }

        wykonajEventy();
        wypiszStatus();

        cout << "Czy chcesz kontynuowac symulacje? (t/n): ";
        char wybor;
        cin >> wybor;
        if (wybor == 'n') {
            break;
        }

        cout << "Czy chcesz zapisac aktualny stan? (t/n): ";
        cin >> wybor;
        if (wybor == 't') {
            zapiszLog("symulacja_log.txt");
        }

        ++czas;
    }
    cout << "Symulacja zakonczyla sie po " << czas << " turach." << endl;
}

// Czyœci konsolê
void Symulacja::clearConsole() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
    naglowek();
}

// Wypisuje nag³ówek symulacji
void Symulacja::naglowek() const {
    cout << "================================================================================================" << endl;
    cout << "************************************** SYMULATOR LOTNISKA **************************************" << endl;
    cout << "================================================================================================" << endl;
    cout << endl;
}


// Pobór danych 
bool wprowadzLiczbePasow(int& liczbaPasow) {
    cout << "Wprowadz liczbe pasow: ";
    cin >> liczbaPasow;
    if (cin.fail() || liczbaPasow <= 0) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout <<  "Niepoprawna dana wejsciowa" << endl;
        return false;
    }
    return true;
}

bool wprowadzWielkoscPasow(int& wielkoscPasow) {
    cout << "Wprowadz wielkosc pasow (wartosc od 100 do 500): ";
    cin >> wielkoscPasow;
    if (cin.fail() || wielkoscPasow < 100 || wielkoscPasow > 500) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout <<  "Niepoprawna dana wejsciowa" << endl;
        return false;
    }
    return true;
}

bool wprowadzWystepowanieEventow(int& randEvents) {
    cout << "Wystepowanie zdarzen losowych (1 = tak, 0 = nie): ";
    cin >> randEvents;
    if (cin.fail() || (randEvents != 0 && randEvents != 1)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Niepoprawna dana wejsciowa" << endl;
        return false;
    }
    return true;
}

bool wprowadzLiczbeTur(int& liczbaTur) {
    cout << "Wprowadz liczbe tur symulacji: ";
    cin >> liczbaTur;
    if (cin.fail() || liczbaTur <= 0) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout <<  "Niepoprawna dana wejsciowa" << endl;
        return false;
    }
    return true;
}

// Tworzy symulacjê na podstawie danych wprowadzonych rêcznie przez u¿ytkownika
Symulacja reczneWprowadzanie() {
    int liczbaPasow, rozmiarPasow, randEvent, liczbaTur;
    bool poprawneDane = false; // Zmieniamy na false, aby rozpocz¹æ pêtlê

    cout << "----------------------------------- RECZNE WPROWADZANIE DANYCH ---------------------------------" << endl;
    while (!poprawneDane) { // U¿ywamy while zamiast do-while, aby kontrolowaæ pêtlê lepiej
        poprawneDane = true; // Zak³adamy poprawne dane na pocz¹tku iteracji

        if (!wprowadzLiczbePasow(liczbaPasow)) {
            poprawneDane = false;
            continue;
        }
        if (!wprowadzWielkoscPasow(rozmiarPasow)) {
            poprawneDane = false;
            continue;
        }
        if (!wprowadzWystepowanieEventow(randEvent)) {
            poprawneDane = false;
            continue;
        }
        if (!wprowadzLiczbeTur(liczbaTur)) {
            poprawneDane = false;
            continue;
        }
    }

    return Symulacja(liczbaPasow, rozmiarPasow, randEvent == 1, liczbaTur);
}


// Tworzy symulacjê na podstawie danych z pliku
Symulacja wprowadzanieZpliku(const string& plik) {
    ifstream file(plik);
    if (!file.is_open()) {
        cout << "Nie mozna otworzyc pliku: " << plik << endl;
        return Symulacja(0, 0, false, 0);
    }

    int liczbaPasow = 0, rozmiarPasow = 0, randEvent = 0, liczbaTur = 0;
    string line;

    while (getline(file, line)) {
        stringstream ss(line);
        string key;
        ss >> key;

        if (key == "Liczba") {
            ss.ignore(numeric_limits<streamsize>::max(), ':');
            ss >> liczbaPasow;
        }
        else if (key == "Wielkosc") {
            ss.ignore(numeric_limits<streamsize>::max(), ':');
            ss >> rozmiarPasow;
        }
        else if (key == "Wystepowanie") {
            ss.ignore(numeric_limits<streamsize>::max(), ':');
            ss >> randEvent;
        }
        else if (key == "Dlugosc") {
            ss.ignore(numeric_limits<streamsize>::max(), ':');
            ss >> liczbaTur;
        }
    }

    file.close();

    if (liczbaPasow <= 0 || rozmiarPasow < 100 || rozmiarPasow > 500 || (randEvent != 0 && randEvent != 1) || liczbaTur <= 0) {
        cout << "Niepoprawne dane w pliku. Symulacja nie moze zostac uruchomiona." << endl;
        return Symulacja(0, 0, false, 0);
    }

    cout << "------------------------------------------------------------------------------------------------" << endl;
    cout << "Wczytane dane:" << endl;
    cout << "------------------------------------------------------------------------------------------------" << endl;
    cout << "Liczba pasow: " << liczbaPasow << endl;
    cout << "Wielkosc pasow: " << rozmiarPasow << endl;
    cout << "Wystepowanie zdarzen losowych: " << (randEvent == 1 ? "tak" : "nie") << endl;
    cout << "Liczba tur symulacji: " << liczbaTur << endl;
    cout << "Wcisnij enter aby rozpoczac symulacje: ";
    cin.ignore();
    cin.get();

    return Symulacja(liczbaPasow, rozmiarPasow, randEvent == 1, liczbaTur);
}

// Czyœci dane wejœciowe w konsoli
void czyszczenie() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Wypisuje nag³ówek symulacji
void naglowek() {
    cout << "================================================================================================" << endl;
    cout << "************************************** SYMULATOR LOTNISKA **************************************" << endl;
    cout << "================================================================================================" << endl;
    cout << endl;
}

// Wybiera sposób wprowadzania danych do symulacji
Symulacja wybierzOpcje() {
    int wybor;
    cout << "Wybierz opcje wprowadzania danych do symulacji:" << endl;
    cout << "Wprowadz dane recznie: 1" << endl;
    cout << "Wprowadz dane z pliku: 2" << endl;
    cout << "Wybierz opcje: ";
    cin >> wybor;

    if (wybor == 1) {
        return reczneWprowadzanie();
    }
    else if (wybor == 2) {
        cout << "**************************************** ODCZYT Z PLIKU ****************************************" << endl;
        cout << "Podaj nazwe pliku: ";
        string plik;
        cin >> plik;
        return wprowadzanieZpliku(plik);
    }
    else {
        cout << "Nieprawidlowa opcja. Wybierz ponownie." << endl;
        czyszczenie();
        return wybierzOpcje();
    }
}
