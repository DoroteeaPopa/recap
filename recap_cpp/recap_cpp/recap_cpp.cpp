// recap_cpp.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>

/*Problema 1: Inversarea unui șir de caractere „In-Place” (Pointeri & Arrays)Cerință: Scrie o funcție care primește ca parametru 
un șir de caractere în stil C (array de char, terminat cu \0) și îl inversează direct în memorie, fără a folosi un string suplimentar 
sau un alt array.Semnătură funcție: void inverseazaSir(char* str)Exemplu: Dacă primește "clasa", în memorie șirul trebuie să devină 
"asalc".Ce urmărește recrutorul: Abilitatea de a lucra cu pointeri (doi pointeri: unul la început, unul la final) și evitarea consumului
suplimentar de memorie (Complexitate $O(1)$ spațiu).


Problema 2: Eliminarea duplicatelor dintr-un vector sortatCerință: Se dă un vector de întregi modificat deja sortat crescător. Scrie o \
funcție care elimină duplicatele direct din el și returnează noua lungime a vectorului. Nu ai voie să folosești containere suplimentare 
(gen un alt vector sau std::set).Semnătură funcție: int eliminaDuplicate(int arr[], int n)Exemplu: Pentru arr = {1, 1, 2, 2, 3, 4, 4}, funcția
modifică vectorul în {1, 2, 3, 4, ...} și returnează 4.Ce urmărește recrutorul: Tehnica „celor doi indici” (one slow-runner, one fast-runner)
și optimizarea complexității (trebuie să meargă în $O(n)$ ca timp, dintr-o singură parcurgere).

Problema 3: Lucrul pe biți (Bit Manipulation - Clasică la firme tehnice/embedded)
Cerință: Scrie o funcție care primește un număr întreg fără semn (unsigned int) și returnează numărul de biți de 1 din reprezentarea lui binară.

Semnătură funcție: int numaraBiti(unsigned int n)

Exemplu: Pentru n = 11 (în binar este 1011), funcția va returna 3.

Ce urmărește recrutorul: Cunoașterea operatorilor pe biți (&, >>), esențiali pentru eficiență maximă.


Problema4
Cerință:
Creează o clasă în C++ numită SenzorViteza care să respecte următoarele reguli:

Atribute private:

vitezaCurenta (de tip int).

Metode publice:

Un constructor implicit care să inițializeze vitezaCurenta cu 0.

O metodă setViteza(int v) care să modifice viteza. Condiție de siguranță: Viteza nu poate fi mai mică de 0 și nici mai 
mare de 250. Dacă primește o valoare greșită (ex: -10 sau 300), viteza curentă nu se modifică deloc.

O metodă getViteza() care returnează viteza curentă.

O metodă avertizareDepasire(int limita) care returnează true (sau 1) dacă viteza curentă este strict mai mare decât limita,
și false (sau 0) în caz contrar.*/


#include <iostream>

void inverseazaSir(char* str) {
    if (str == nullptr || *str == '\0') return; // Gardă de siguranță (bună practică la interviu)

    char* ptr = str;

    // 1. Mutăm ptr la ultimul caracter valid (înainte de '\0')
    while (*ptr != '\0') {
        ptr++;
    }
    ptr--; // Dăm un pas înapoi de pe '\0' pe ultima literă

    // 2. Inversăm mergând spre mijloc
    while (str < ptr) {
        // Păstrăm litera din stânga într-un 'pahar' temporar
        char temp = *str;

        // Punem litera din dreapta în stânga
        *str = *ptr;

        // Punem valoarea din pahar în dreapta
        *ptr = temp;

        // Mutăm pointerii: cel din stânga înainte, cel din dreapta înapoi
        str++;
        ptr--;
    }
}


// Trimitem neapărat și lungimea 'n' a vectorului
int eliminaDuplicate(int arr[], int n) {
    if (n == 0 || n == 1) return n; // Cazuri de bază

    int indexScriere = 1; // Primul element (arr[0]) este mereu unic, deci începem de la 1

    for (int i = 1; i < n; i++) {
        // Dacă elementul curent este diferit de cel de dinainte, înseamnă că e unic!
        if (arr[i] != arr[i - 1]) {
            arr[indexScriere] = arr[i]; // Îl mutăm în față, compactând vectorul
            indexScriere++; // Incrementăm poziția de scriere
        }
    }

    return indexScriere; // Returnează noua lungime a vectorului curățat
}

int numaraBiti(unsigned int n) {

    int ct = 0;
    while (n > 0) {
        n = n & (n - 1); // Șterge cel mai din dreapta bit de 1
        ct++;            // Am găsit un bit de 1, îl numărăm
    }
    return ct;
}


class SenzorViteza {
    int vitezaCurenta;

    public: SenzorViteza() {
        vitezaCurenta = 0;
    }

    void setViteza(int v) {
        if (v > 0 && v <= 250) {
            vitezaCurenta = v;
        }
    }

    int getViteza() {
        return vitezaCurenta;
    }

    bool avertizareDepasire(int limita) {
        if (vitezaCurenta > limita) {
            return true;
        }
        else {
            return false;
        }
    }
};

int main() {
    //pb1
    char str[] = "clasa";

    inverseazaSir(str);

    std::cout << "problema1\n";
    std::cout << str << '\n'; // Va afișa corect: asalc

    //pb2
    int arr[] = { 1, 2, 2, 3, 4, 4, 5 };
    int n = sizeof(arr) / sizeof(arr[0]); // Așa se află lungimea unui vector în main!

    int nouaLungime = eliminaDuplicate(arr, n);

    std::cout << "Problema 2\n";
    std::cout << "Noua lungime: " << nouaLungime << "\n"; // Va afișa 5

    std::cout << "Vectorul modificat: ";
    for (int i = 0; i < nouaLungime; i++) {
        std::cout << arr[i] << " "; // Va afișa: 1 2 3 4 5
    }

    //pb3
    unsigned int nr = 11;

    std::cout << "Problema 3\n";
    std::cout << "Nr de biti este:"<< numaraBiti(nr) <<"\n";


    //pb4-clase
    SenzorViteza senzor;

    // Test 1: Viteza inițială ar trebui să fie 0
    // Test 2: Setăm o viteză validă
    senzor.setViteza(60);
    // getViteza() ar trebui să returneze 60

    // Test 3: Setăm o viteză invalidă
    std::cout << senzor.getViteza();
    // getViteza() ar trebui să rămână tot 60 (valoarea ignorată)

    // Test 4: Avertizare depășire
    // avertizareDepasire(50) ar trebui să returneze true (60 > 50)


    return 0;


}



