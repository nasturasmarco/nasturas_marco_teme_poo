#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string>
#include <fstream>
using namespace std;
class Laptop
{
    //private:
    //folosim protected pentru a creea clase derivate
protected:
    const int id;
    string denumire;
    int diagonala;
    int rezolutie;
    int spatiu_stocare;
    int memorie_ram;
    int nrprocese;
    float* procese_active;
public:
    static int NrLaptopuri;
    //Constructor Default
    Laptop() :id(++NrLaptopuri)
    {
        this->denumire = "Default";
        this->diagonala = 0;
        this->rezolutie = 0;
        this->spatiu_stocare = 0;
        this->memorie_ram = 0;
        this->nrprocese = 0;
        this->procese_active = nullptr;
    }
    //Constructor cu toti parametrii
    Laptop(int id, string denumire, int diagonala, int rezolutie, int spatiu_stocare, int memorie_ram, int nrprocese, float* procese_active) :id(id)
    {
        this->denumire = denumire;
        this->diagonala = diagonala;
        this->rezolutie = rezolutie;
        this->spatiu_stocare = spatiu_stocare;
        this->memorie_ram = memorie_ram;
        this->nrprocese = nrprocese;
        this->procese_active = new float[nrprocese];
        for (int i = 0; i < this->nrprocese; i++)
            this->procese_active[i] = procese_active[i];
        NrLaptopuri++;
    }
    //Constructor cu 3 parametrii
    Laptop(int id, string denumire, int spatiu_stocare, int memorie_ram) :id(id)
    {
        this->denumire = denumire;
        this->diagonala = 0;
        this->rezolutie = 0;
        this->spatiu_stocare = spatiu_stocare;
        this->memorie_ram = memorie_ram;
        this->nrprocese = 0;
        this->procese_active = nullptr;
        NrLaptopuri++;
    }
    //Constructorul de copiere
    Laptop(const Laptop& l) :id(++NrLaptopuri)
    {

        this->denumire = l.denumire;
        this->diagonala = l.diagonala;
        this->rezolutie = l.rezolutie;
        this->spatiu_stocare = l.spatiu_stocare;
        this->memorie_ram = l.memorie_ram;
        this->nrprocese = l.nrprocese;
        this->procese_active = new float[l.nrprocese];
        for (int i = 0; i < l.nrprocese; i++)
            this->procese_active[i] = l.procese_active[i];
        NrLaptopuri++;
    }
    //Operatorul =
    void operator=(const Laptop& l)
    {
        this->denumire = l.denumire;
        this->diagonala = l.diagonala;
        this->rezolutie = l.rezolutie;
        this->spatiu_stocare = l.spatiu_stocare;
        this->memorie_ram = l.memorie_ram;
        this->nrprocese = l.nrprocese;
        if (this->procese_active != nullptr)
        {
            delete[] this->procese_active;
            this->procese_active = nullptr;
        }
        if (l.procese_active != nullptr)
        {
            this->procese_active = new float[l.nrprocese];
            for (int i = 0; i < l.nrprocese; i++)
                this->procese_active[i] = l.procese_active[i];
        }
        else
            this->procese_active = nullptr;
    }
    //Afisarea clasei
    void afisareLaptop()
    {
        cout << endl << "ID: " << this->id;
        cout << endl << "Denumire Laptop: " << this->denumire;
        cout << endl << "Diagonala ecranului:  " << this->diagonala << " inch ";
        cout << endl << "Rezolutia ecranului: " << this->rezolutie << "hz";
        cout << endl << "Spatiul de stocare: " << this->spatiu_stocare << "GB";
        cout << endl << "Memoria RAM: " << this->memorie_ram << "GB";
        cout << endl << "Numar procese: " << this->nrprocese;
        for (int i = 0; i < this->nrprocese; i++)
        {
            cout << endl << "Procesul " << i + 1 << " este: " << this->procese_active[i] << "    (0 inactiv/ 1 activ)";
        }
    }
    //Getter
    int getDiagonala()
    {
        return this->diagonala;
    }
    int getNrprocese()
    {
        return this->nrprocese;
    }
    //Setter
    void setNrprocese(int nrprocesenou)
    {
        if (nrprocesenou >= 0)
            this->nrprocese = nrprocesenou;
        else
            throw"Numarul de procese introdus este invalid!";
    }
    //Getter pt vector alocat dinamic
    float* getProceseActive()
    {
        float* ProceseActiveNou = new float[this->nrprocese];
        for (int i = 0; i < nrprocese; i++)
            ProceseActiveNou[i] = this->procese_active[i];
        return ProceseActiveNou;
    }
    //Setter pt vector alocat dinamic
    void setNrProceseActive(float* procese, int Nr)
    {
        setNrprocese(Nr);
        if (this->procese_active != nullptr)
            delete[] this->procese_active;
        this->procese_active = new float[Nr];
        for (int i = 0; i < Nr; i++)
            this->procese_active[i] = procese[i];
        delete[] procese;
    }
    //Destructor
    ~Laptop()
    {
        if (this->procese_active != nullptr)
            delete[] this->procese_active;
    }
    //Operator <
    bool operator<(const Laptop& l)
    {
        return this->memorie_ram < l.memorie_ram;
    }
    //Operator +
    void operator+=(int spatiu_stocare)
    {
        this->spatiu_stocare += spatiu_stocare;
    }
    //Operator Negatie!
    bool operator!()
    {
        return this->nrprocese > 0;
    }
    //Operator functie
    float operator()(float memorie_ram_deadaugat)
    {
        return this->memorie_ram + memorie_ram_deadaugat;
    }
    //Operator index
    float& operator[](int index)
    {
        if (index >= 0 && index < this->nrprocese)
            return this->procese_active[index];
        else
            throw exception();
    }
    //Operator <</ operator de afisare
    friend void operator<<(ostream& out, Laptop lap)
    {
        out << endl << "Operator de afisare: ";
        out << endl << "Id: " << lap.id;
        out << endl << "Denumire: " << lap.denumire;
        out << endl << "Diagonala: " << lap.diagonala;
        out << endl << "Rezolutie: " << lap.rezolutie;
        out << endl << "Spatiu stocare: " << lap.spatiu_stocare;
        out << endl << "Memorie RAM: " << lap.memorie_ram;
        out << endl << "Numar procese: " << lap.nrprocese;
        if (lap.procese_active != nullptr)
        {
            out << endl << "Procese active: ";
            for (int i = 0; i < lap.nrprocese; i++)
                out << endl << lap.procese_active[i] << "    (0 inactiv/ 1 activ) ";

        }
    }
    //Operator >>/operator de citire
    friend void operator>>(istream& in, Laptop& lap)
    {
        cout << endl << "Denumire Laptop: ";
        in >> lap.denumire;
        cout << endl << "Diagonala ecran: ";
        in >> lap.diagonala;
        cout << endl << "Rezolutie ecran: ";
        in >> lap.rezolutie;
        cout << endl << "Spatiu stocare: ";
        in >> lap.spatiu_stocare;
        cout << endl << "Memorie RAM: ";
        in >> lap.memorie_ram;
        cout << endl << "Numar de procese: ";
        in >> lap.nrprocese;
        if (lap.procese_active != nullptr)
        {
            delete[] lap.procese_active;
            lap.procese_active = nullptr;
        }
        if (lap.nrprocese > 0)
        {
            lap.procese_active = new float[lap.nrprocese];
            for (int i = 0; i < lap.nrprocese; i++)
            {
                cout << endl << "Procesul este: ";
                in >> lap.procese_active[i];
            }
        }
        else
        {
            lap.procese_active = nullptr;
            lap.nrprocese = 0;
        }
    }
    //postincrementare
    Laptop operator++(int)
    {
        Laptop copie = *this;
        this->memorie_ram++;
        return copie;
    }
    //preincrementare
    Laptop operator++()
    {
        this->memorie_ram++;
        return *this;
    }
    //operator cast explicit
    explicit operator int()
    {
        return this->memorie_ram;
    }
    //Scriere in fisier text
    friend void operator<<(fstream& out, const Laptop& lap)
    {
        out << lap.denumire << endl;
        out << lap.diagonala << endl;
        out << lap.rezolutie << endl;
        out << lap.spatiu_stocare << endl;
        out << lap.memorie_ram << endl;
        out << lap.nrprocese << endl;
        for (int i = 0; i < lap.nrprocese; i++)
            out << lap.procese_active[i] << " ";
        if (lap.nrprocese > 0)
            out << endl;
    }
    //Citire din fisier text
    friend void operator>>(ifstream& in, Laptop& lap)
    {
        in >> lap.denumire;
        in >> lap.diagonala;
        in >> lap.rezolutie;
        in >> lap.spatiu_stocare;
        in >> lap.memorie_ram;
        in >> lap.nrprocese;
        if (lap.procese_active != nullptr)
        {
            delete[] lap.procese_active;
            lap.procese_active = nullptr;
        }
        if (lap.nrprocese > 0)
        {
            lap.procese_active = new float[lap.nrprocese];
            for (int i = 0; i < lap.nrprocese; i++)
                in >> lap.procese_active[i];
        }
        else
        {
            lap.procese_active = nullptr;
            lap.nrprocese = 0;
        }
    }
};
int Laptop::NrLaptopuri = 0;
//Mostenire / clasa derivata
class LaptopGaming :public Laptop
{
private:
    string placavideo;
    bool iluminare_rgb;
public:
    //Constructorul default
    LaptopGaming() :Laptop()
    {
        this->placavideo = "Integrata";
        this->iluminare_rgb = false;
    }
    //Constructorul cu toti parametrii
    LaptopGaming(int id, string denumire, int diagonala, int rezolutie, int spatiu_stocare, int memorie_ram, int nrprocese,
        float* procese_active, string placavideo, bool iluminare_rgb)
        :Laptop(id, denumire, diagonala, rezolutie, spatiu_stocare, memorie_ram, nrprocese, procese_active)
    {
        this->placavideo = placavideo;
        this->iluminare_rgb = iluminare_rgb;
    }
    //Afisarea
    void afisareLaptopGaming()
    {
        this->Laptop::afisareLaptop();
        cout << endl << "Placa video: " << this->placavideo;
        cout << endl << "Iluminare RGB: " << (this->iluminare_rgb ? "DA" : "NU");
    }
};
class LaptopPret :public Laptop {
private:
    float pret;
public:
    LaptopPret() :Laptop()
    {
        this->pret = 0;
    }
    LaptopPret(int id, string denumire, int diagonala, int rezolutie, int spatiu_stocare, int memorie_ram, int nrprocese,
        float* procese_active, float pret) :Laptop(id, denumire, diagonala, rezolutie, spatiu_stocare, memorie_ram, nrprocese, procese_active)
    {
        this->pret = pret;
    }
    void afisareLaptopPret()
    {
        this->Laptop::afisareLaptop();
        cout << endl << "Pretul Laptopului este: " << this->pret;
    }
};
int main()
{
    //Exceptii cu throw and catch implementand set si get
    Laptop Asus;
    try {
        Asus.setNrprocese(-2);
    }
    catch (const char* mesaj)
    {
        cout << endl << mesaj;
    }
    cout << endl << "Noul numar de procese este: " << Asus.getNrprocese();
    Asus.setNrProceseActive(new float[3] {0, 1, 1}, 3);
    float* vectorprocese = Asus.getProceseActive();
    cout << endl << "Noile procese sunt: ";
    for (int i = 0; i < 3; i++)
        cout << vectorprocese[i] << " ";
    //Asus.afisareLaptop();
    delete[] vectorprocese;
    Asus.afisareLaptop();
    Laptop* Lenovo = new Laptop(2, "Lenovo", 1024, 24);
    Lenovo->afisareLaptop();
    delete Lenovo;
    float* lista_procese = new float[4] {0, 1, 1, 0};
    Laptop* Acer = new Laptop(3, "Acer", 15, 75, 512, 16, 4, lista_procese);
    Acer->afisareLaptop();
    //Implementare constructorul de copiere
    Laptop MacBook = *Acer;
    MacBook.afisareLaptop();
    //Implementare operatorul=
    Asus = *Acer;
    Asus.afisareLaptop();
    delete Acer;
    //Implementare operatori
    float* lprocese1 = new float[6] {0, 1, 1, 0, 0, 1};
    Laptop* L1 = new Laptop(5, "L1", 16, 165, 1024, 32, 6, lprocese1);
    float* lprocese2 = new float[5] {0, 1, 1, 0, 1};
    Laptop* L2 = new Laptop(6, "L2", 17, 90, 1024, 16, 5, lprocese2);
    //(<)
    if (*L1 < *L2)
        cout << endl << "Laptopul L1 are mai multa memorie ram decat laptopul L2";
    else
        cout << endl << "Laptopul L2 are mai multa memorie ram decat laptopul L1";
    cout << endl << "Am construit " << Laptop::NrLaptopuri << " laptopuri!";
    //(+)
    float sumaprocese = 0;
    *L1 += 1024;
    L1->afisareLaptop();
    //(!)
    if (!(*L1))
        cout << endl << "Numarul de procese din L1 este pozitiv";
    else
        cout << endl << "Numarul de procese din L1 este negativ";
    //Operator functie()
    float memorieL2 = (*L2)(16);
    cout << endl << "Noua memorie a Laptopului L2 daca adaugam inca o placuta RAM de 16GB ar fi de: " << memorieL2;
    //Operator index
    try {
        cout << endl << "Primul proces L1: " << (*L1)[0];
        (*L1)[0] = 1;
        cout << endl << "Primul proces dupa modificare: " << (*L1)[0];
        cout << endl << (*L1)[10];
    }
    catch (const exception& e)
    {
        cout << endl << "Eroare la indexare " << e.what();
    }
    //Opeeratorul de afisare
    cout << *L2;
    //Operatorul de citire
    Laptop LaptopNou;
    cin >> LaptopNou;
    cout << LaptopNou;
    //postincrementare
    Laptop L3 = Asus++;
    Asus.afisareLaptop();
    //preincrementare
    Laptop L4 = ++Asus;
    L4.afisareLaptop();
    Asus.afisareLaptop();
    //operator cast explicit
    cout << endl << "Memorie RAM (cast explicit): " << (int)(*L2);
    //Clasa derivata
    float* procGaming = new float[2] {1, 0};
    LaptopGaming lg1(10, "ROG STRIX", 16, 165, 1024, 32, 2, procGaming, "RTX 4070", true);
    lg1.afisareLaptopGaming();
    delete[] procGaming;

    float* procPret = new float[4] {0, 0, 0, 1};
    LaptopPret lp1(11, "HP NoteBook", 14, 75, 512, 16, 4, procPret, 3599);
    lp1.afisareLaptopPret();
    delete[] procPret;
    //Fisiere
    //Scrierea in fisier
    fstream fout("Laptop.txt", ios::out);
    fout << *L2;
    //Citire din fisiere
    Laptop laptopDinFisier;
    ifstream fin("Laptop.txt", ios::in);
    fin >> laptopDinFisier;
    fin.close();
    cout << laptopDinFisier;

}
