#include <iostream>
#include <string>

using namespace std;

class Produs {
private:
	double pret = 0.0;
	string denumire = "Necunoscut";

public:
	Produs() {}

	Produs(string denumire, double pret) {
		this->denumire = denumire;
		this->pret = pret;
	}

	double getPret() const {
		return this->pret;
	}

	string getDenumire() const {
		return this->denumire;
	}
};

class Comanda {
private:
	// 1:m
	Produs* produse;
	int nrProduse;
	string codComanda;

public:
	Comanda(int nrP, string cod, string* denumiri, double* preturi) {
		this->nrProduse = nrP;
		this->codComanda = cod;
		if (nrP > 0 && denumiri != nullptr && preturi != nullptr) {
			this->produse = new Produs[nrP];
			for (int i = 0; i < nrP; i++) {
				this->produse[i] = Produs(denumiri[i], preturi[i]);
			}
		} else {
			this->produse = nullptr;
			this->nrProduse = 0;
		}
	}

	Produs& operator[](int index) {
		if (index >= 0 && index < this->nrProduse) {
			return this->produse[index];
		} else {
			throw out_of_range("Index-ul produsului este in afara intervalului!");
		}
	}

	string getCodComanda() const {
		return this->codComanda;
	}

	int getNrProduse() const {
		return this->nrProduse;
	}

	Comanda(const Comanda& c) {
		this->nrProduse = c.nrProduse;
		this->codComanda = c.codComanda;
		if (c.produse != nullptr && c.nrProduse > 0) {
			this->produse = new Produs[c.nrProduse];
			for (int i = 0; i < c.nrProduse; i++) {
				this->produse[i] = c.produse[i];
			}
		} else {
			this->produse = nullptr;
		}
	}

	~Comanda() {
		if (this->produse != nullptr) {
			delete[] this->produse;
			this->produse = nullptr;
		}
	}
};

int main() {
	string* denumiri = new string[2]{ "Tastatura", "Mouse" };
	double* preturi = new double[2]{ 249.99, 129.50 };

	Comanda c1(2, "CMD-101", denumiri, preturi);
	cout << endl << "Primul produs din comanda "
		<< c1.getCodComanda() << " este "
		<< c1[0].getDenumire() << " (" << c1[0].getPret() << " lei).";

	delete[] denumiri;
	delete[] preturi;

	Comanda c2 = c1;
	cout << endl << "Al doilea produs din comanda "
		<< c2.getCodComanda() << " este "
		<< c2[1].getDenumire() << " (" << c2[1].getPret() << " lei)." << endl;

	return 0;
}
