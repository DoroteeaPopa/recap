// recap_cpp.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>

/*Problema 1: Inversarea unui șir de caractere „In-Place” (Pointeri & Arrays)Cerință: Scrie o funcție care primește ca parametru 
un șir de caractere în stil C (array de char, terminat cu \0) și îl inversează direct în memorie, fără a folosi un string suplimentar 
sau un alt array.Semnătură funcție: void inverseazaSir(char* str)Exemplu: Dacă primește "clasa", în memorie șirul trebuie să devină 
"asalc".Ce urmărește recrutorul: Abilitatea de a lucra cu pointeri (doi pointeri: unul la început, unul la final) și evitarea consumului
suplimentar de memorie (Complexitate $O(1)$ spațiu).*/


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

int main() {
    char str[] = "clasa";

    inverseazaSir(str);

    std::cout << str; // Va afișa corect: asalc
    return 0;
}



