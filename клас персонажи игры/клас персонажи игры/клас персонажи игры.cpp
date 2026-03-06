// клас персонажи игры.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
using namespace std;

class Personaj
{
protected:
    string nume;
    int nivel, experienta, viata;

public:
    Personaj(string nume, int nivel = 1, int experienta = 0, int viata = 100)
        : nume(nume), nivel(nivel), experienta(experienta), viata(viata) {}

    void primesteDamage(int damage)
    {
        if (viata >= damage)
        {
            viata -= damage;
            cout << nume << " a fost afectat cu " << damage << " puncte" << endl;
        }
        else
        {
            viata = 0;
            cout << nume << " nu mai are puncte de viata" << endl;
        }
    }

    void castigaExperienta(int experienta)
    {
        this->experienta += experienta;
        if (this->experienta >= 100)
        {
            nivel++;
            this->experienta -= 100;
            cout << "Personajul a trecut nivelul " << nivel << endl;
        }
    }

    virtual void afisare()
    {
        cout << "Nume: " << nume << ", Nivel: " << nivel << ", Experienta: " << experienta << ", Viata: " << viata << endl;
    }
};

class Arcas : public Personaj
{
    int nrSageti;
public:
    Arcas(string nume, int nivel = 1, int experienta = 0, int viata = 100, int nrSageti = 25)
        : Personaj(nume, nivel, experienta, viata), nrSageti(nrSageti) {}

    int ataca()
    {
        int damage = 0;
        if (nrSageti >= 1)
        {
            nrSageti--;
            damage = 3 * nivel;
            cout << "Arcasul " << nume << " a provocat un damage de " << damage << " puncte de viata" << endl;
        }
        else
            cout << "Arcasul " << nume << " nu mai are sageti" << endl;
        return damage;
    }

    void colecteazaSageti(int nrsageti)
    {
        this->nrSageti += nrsageti;
    }

    void afisare() override
    {
        Personaj::afisare();
        cout << " si numar de sageti: " << nrSageti << endl;
    }
};

class Vrajitor : public Personaj
{
    int magie;
public:
    Vrajitor(string nume, int nivel = 1, int experienta = 0, int viata = 100, int magie = 50)
        : Personaj(nume, nivel, experienta, viata), magie(magie) {}

    int ataca()
    {
        int damage = 0;
        if (magie >= 10)
        {
            magie -= 10;
            damage = 5 * nivel;
            cout << "Vrajitorul " << nume << " a provocat un damage de " << damage << " puncte de viata" << endl;
        }
        else
            cout << "Vrajitorul " << nume << " nu mai are magie" << endl;
        return damage;
    }

    void regenereazaMana(int mana)
    {
        this->magie += mana;
    }

    void afisare() override
    {
        Personaj::afisare();
        cout << " si nivel de magie: " << magie << endl;
    }
};

class Luptator : public Personaj
{
    int putere;
public:
    Luptator(string nume, int nivel = 1, int experienta = 0, int viata = 100, int putere = 15)
        : Personaj(nume, nivel, experienta, viata), putere(putere) {}

    int ataca()
    {
        int damage = 0;
        if (putere >= 10)
        {
            putere -= 10;
            damage = putere * nivel;
            cout << "Luptatorul " << nume << " a atacat cu sabia si a provocat " << damage << " damage!" << endl;
        }
        else
            cout << "Luptatorul " << nume << " nu mai are putere" << endl;
        return damage;
    }

    void afisare() override
    {
        Personaj::afisare();
        cout << " si puterea: " << putere << endl;
    }
};

int main()
{
    Vrajitor vrajitor("Gandalf");
    Arcas arcas("Legolas");
    Luptator luptator("Aragorn", 2, 10, 200, 15);

    vrajitor.afisare();
    luptator.afisare();
    arcas.afisare();

    int damage_arcas = arcas.ataca();
    int damage_luptator = luptator.ataca();

    arcas.primesteDamage(damage_luptator);
    luptator.primesteDamage(damage_arcas);

    arcas.castigaExperienta(10);
    luptator.castigaExperienta(10);

    arcas.colecteazaSageti(5);
}
