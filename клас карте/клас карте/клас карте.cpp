// клас карте.cpp : This file contains the 'main' function. Program execution begins and ends there.
//
#include <iostream>
#include <vector>
#include <string>

class Carte {
private:
    std::string autori;
    std::string titlu;
    int anAparitie;
    std::string editura;

public:

    Carte() : autori(""), titlu(""), anAparitie(0), editura("") {}
    Carte(std::string autori, std::string titlu, int anAparitie, std::string editura) : autori(autori),
        titlu(titlu), anAparitie(anAparitie), editura(editura) {}

    std::string getTitlu()
    {
        return titlu;
    }

    int getAnAparitie()
    {
        return anAparitie;
    }

    std::string getAutori()
    {
        return autori;
    }

    bool operator == (Carte c) {
        if (autori == c.autori && titlu == c.titlu && anAparitie == c.anAparitie && editura == c.editura)
        {
            return true;
        }
        return false;
    }

    bool operator!=(Carte c)
    {
        /*if (autori == c.autori && titlu == c.titlu && anAparitie == c.anAparitie && editura == c.editura)
        {
            return false;
        }
        return true;*/

        if (!(*this == c))
            return true;
        else
            return false;

    }

    friend std::ostream& operator<<(std::ostream& out, const Carte& c) {
        out << "Autori: " << c.autori << ", Titlu: " << c.titlu << ", An: " << c.anAparitie << ", Editura: " << c.editura << "\n";
        return out;
    }


    friend std::istream& operator >>(std::istream& is, Carte& c)
    {
        std::cout << "Introduceti numele autorilor ";
        getline(is, c.autori);
        std::cout << "Introduceti titlul cartii ";
        getline(is, c.titlu);
        std::cout << "Introduceti anul aparitiei ";
        is >> c.anAparitie;
        is.ignore();
        std::cout << "Introduceti editura ";
        getline(is, c.editura);

        return is;
    }


};

Carte cautareDupaTitlu(std::vector<Carte> carti, std::string titlu)
{
    for (int i = 0; i < carti.size(); i++)
    {
        if (carti[i].getTitlu() == titlu)
            return carti[i];
    }

    return Carte();
}

std::vector<Carte> cautareDupaAn(std::vector<Carte> carti, int an) {
    std::vector<Carte> aparuteInAcelasiAn;
    for (int i = 0; i < carti.size(); i++)
        if (carti[i].getAnAparitie() == an) {
            aparuteInAcelasiAn.push_back(carti[i]);
        }

    return aparuteInAcelasiAn;
}

std::vector<Carte> cautareDupaAutor(std::vector<Carte> carti, std::string autor) {
    std::vector<Carte> cuAcelasiAutor;
    for (int i = 0; i < carti.size(); i++)
    {
        std::string autori = carti[i].getAutori();
        int found = autori.find(autor);
        if (!(found == std::string::npos)) {
            cuAcelasiAutor.push_back(carti[i]);
        }

    }


    return cuAcelasiAutor;
};

int main()
{
    Carte c1, c2;

    //std::cin >> c1 >> c2;
    //std::cout << c1 << c2;

    /*if (c1 != c2)
        std::cout << "diferite";
    else
        std::cout << "la fel";*/


    std::vector<Carte> carti;
    carti.push_back(Carte("Tolkien", "Stapanul inelelor, vol 1", 2013, "Nemira"));
    carti.push_back(Carte("Tolkien", "Stapanul inelelor, vol 2", 2015, "Nemira"));
    carti.push_back(Carte("Saint Exupery, Tolkien", "Micul print", 2020, "Humanitas"));
    carti.push_back(Carte("Christie", "Crima din Orient Expres", 2013, "Humanitas"));

    Carte c = cautareDupaTitlu(carti, "Dune");

    if (c.getAutori() != "")
    {
        std::cout << c;
    }
    else
    {
        std::cout << "cartea nu a fost gasita\n";
    }

    std::vector<Carte> aparuteInAcelasiAn = cautareDupaAn(carti, 2025);

    if (aparuteInAcelasiAn.size() != 0)
    {
        for (int i = 0; i < aparuteInAcelasiAn.size(); i++)
            std::cout << aparuteInAcelasiAn[i];
    }
    else
    {
        std::cout << "nu exista carti aparute in anul specificat \n";
    }

    std::vector<Carte> cuAcelasiAutor = cautareDupaAutor(carti, "Tolkien");

    if (cuAcelasiAutor.size() != 0)
    {
        for (int i = 0; i < cuAcelasiAutor.size(); i++)
            std::cout << cuAcelasiAutor[i];
    }
    else
    {
        std::cout << "nu exista carti scrisede autorul specificat \n";
    }


}
