#include <iostream>
using namespace std;

//funkcje do sprawdzania błędów 
int getValidatedInt (string prompt){
    int value;
    cout<<prompt<<endl;

    while (!(cin>>value)){
        cout<<"Błąd, musisz wprowadzić poprawną liczbę całkowitą"<<endl;
        cin.clear();
        cin.ignore(10000, '\n');
    }
    cin.ignore(10000, '\n');
    return value;
}

float getValidatedFloat(string prompt){
    float value;
    cout<<prompt<<endl;
    
    while(!(cin>>value)){
        cout<<"Błąd, musisz wprowadzić poprawną liczbę"<<endl;
        cin.clear();
        cin.ignore(10000, '\n');
    }
    cin.ignore(10000, '\n');
    return value;
}


//Program - magazyn
int main()
{
    //znaki domyślne dla ustawień systemu
    setlocale(LC_ALL, "");

    //tablice do przechowywania danych o produktach
    string productNames[100];
    int quantities[100];
    float prices[100];

    //licznik elementów w magazynie
    int counterOfElements = 0; 
    
    //Zarządzanie magazynem
    int option = 0;
    while (option != 6) {
        cout<<endl<<"=== Menu zarządzania magazynem ==="<<endl;
        cout<<"1. Dodaj produkt"<<endl;
        cout<<"2. Wyświetl wszystkie produkty"<<endl;
        cout<<"3. Aktualizuj produkt"<<endl;
        cout<<"4. Usuń produkt"<<endl;
        cout<<"5. Wygeneruj raport magazynu"<<endl;
        cout<<"6. Zakończ"<<endl;

        option = getValidatedInt("Wybierz opcję:");
        
        switch (option){
            //Dodawanie produktu
            case 1: {
                bool duplicateFound = false;
                int duplicateIndex = 0;
                string productName;
                if (counterOfElements<100){
                    cout<<endl<<"Podaj nazwę produktu: "<<endl;
                    getline(cin, productName);
                    productName[0] = toupper(productName[0]);
                    //Obsługa błędu - dodawanie produktu o takiej nazwie jaka już istnieje w magazynie
                    for (int i = 0; i< counterOfElements; i++){
                        //cout<<"nazwa wprowadzona: "<<productName<<", nazwa sprawdzana: "<<productNames[i]<<" indeks: "<<i<<endl;
                        if (productName == productNames[i]){    
                            duplicateFound = true;
                            duplicateIndex = i;
                            break;
                        }      
                    }
                    if (duplicateFound){
                        cout<<"Istnieje już taki produkt, możesz go edytować, ale nie możesz dodać drugiego o takiej samej nazwie\n"
                            <<"Ten produkt ma nr. "<<duplicateIndex+1<<endl;
                    }else{  
                        productNames[counterOfElements] = productName;
                        quantities[counterOfElements] = getValidatedInt("Podaj ilość produktów: ");
                        prices[counterOfElements] = getValidatedFloat("Podaj cene produktu: ");
                        counterOfElements++;
                    }                    
                }else {
                    cout<<"Maksymalna liczba produktów (100) osiągnięta"<<endl;
                }
                break;
            }
            
            //Wyświetlanie raportu
            case 2: {
                int numOfProduct;
                float calculatedPrize;
                cout<<endl<<"=== Raport magazynu ==="<<endl;    
                if (counterOfElements == 0){
                    cout<<"Magazyn jest pusty"<<endl;
                }else{   
                    for (int i=0; i<counterOfElements; i++){
                            calculatedPrize = quantities[i] * prices[i];
                            numOfProduct = i+1;
                            cout<<numOfProduct<<". Produkt: "<<productNames[i]<<", Ilość: "
                                <<quantities[i]<<", Cena jednostkowa: "<<prices[i]<<" zł, Łączna wartość: "
                                <<calculatedPrize<<" zł"<<endl;
                    }
                }
                break;
            }
                

            //Edytowanie produktu
            case 3: {
                cout<<endl;
                if (counterOfElements == 0){
                    cout<<"Magazyn jest pusty"<<endl;
                }else{
                    //Obsługa błędu wybrania nieistiejącego produktu
                    int selectedNumOfProduct;
                    do {
                        selectedNumOfProduct = getValidatedInt("Wybierz numer produktu którego chcesz edytować "
                                                                "(możliwa edycja ilości lub ceny jednostkowej produktu):");
                        if (selectedNumOfProduct>counterOfElements || selectedNumOfProduct<=0){
                            cout<<"Nie istnieje produkt o takim numerze"<<endl<<endl;
                            cin.clear();
                        }
                    } while (selectedNumOfProduct>counterOfElements || selectedNumOfProduct<=0);

                    cout<<"Wybrany produkt to: "<<productNames[selectedNumOfProduct-1]<<" jego ilość to: "
                        <<quantities[selectedNumOfProduct-1]<<" a jego cena to: "<<prices[selectedNumOfProduct-1]<<" zł"<<endl;
                    cout<<"1. Edytuj ilość"<<endl;
                    cout<<"2. Edytuj cenę"<<endl;
                    //Obsługa błędu wybrania opcji spoza zakresu (1-2)
                    int editingOption; 
                    do {
                        editingOption = getValidatedInt("Wybierz opcję:");
                        if (editingOption != 1 && editingOption != 2){
                            cout<<"Nie ma takiej opcji, wybierz 1  lub 2"<<endl<<endl;
                            cin.clear();
                        }
                    } while (editingOption != 1 && editingOption != 2);
                    //Edycja wartości
                    switch (editingOption)
                    {
                    case 1:
                        quantities[selectedNumOfProduct-1] = getValidatedInt("Wprowadź nową ilość: ");
                        break;
                    case 2:
                        prices[selectedNumOfProduct-1] = getValidatedFloat("Wprowadź nową cenę: ");
                        break;
                    default:
                        break;
                    }
                    cout<<"Produkt po edycji: "<<productNames[selectedNumOfProduct-1]<<" jego ilość to: "
                        <<quantities[selectedNumOfProduct-1]<<" a jego cena to: "<<prices[selectedNumOfProduct-1]<<" zł"<<endl;
                }
                break;
            }
                

            //Usuwanie produktu
            case 4: {
                cout<<endl;
                if (counterOfElements == 0){
                    cout<<"Magazyn jest pusty"<<endl;
                }else{
                    //Obsługa błędu wybrania nieistiejącego produktu
                    int selectedNumOfProduct;
                    do {
                        selectedNumOfProduct = getValidatedInt("Wybierz numer produktu którego chcesz usunąć:");
                        if (selectedNumOfProduct>counterOfElements || selectedNumOfProduct<=0){
                            cout<<"Nie istnieje produkt o takim numerze"<<endl<<endl;
                            cin.clear();
                        }
                    } while (selectedNumOfProduct>counterOfElements || selectedNumOfProduct<=0);
                    int realNumOfProduct = selectedNumOfProduct-1;
                    cout<<"Wybrany produkt to: "<<productNames[realNumOfProduct]<<" jego ilość to: "
                        <<quantities[realNumOfProduct]<<" a jego cena to: "<<prices[realNumOfProduct]<<endl;
                    int editingOption = getValidatedInt("Czy na pewno chcesz usunąć ten produkt?\n"
                                                        "Jeśli tak - wybierz 1, jeśli nie - wybierz dowolną inną liczbę");
                    //Usuwanie produktu - przechodzenie po elementach listy i nadpisywanie ich kolejnymi
                    if (editingOption==1){
                        for(realNumOfProduct; realNumOfProduct<counterOfElements-1; realNumOfProduct++){
                            //cout<<"produkt usuwany: "<<productNames[realNumOfProduct]<<endl;
                            //cout<<"produkt przesuwany: "<<productNames[realNumOfProduct+1]<<endl;
                            productNames[realNumOfProduct] = productNames[realNumOfProduct+1];
                            quantities[realNumOfProduct] = quantities[realNumOfProduct+1];
                            prices[realNumOfProduct] = prices[realNumOfProduct+1];
                        }
                        cout<<"Produkt nr. "<<selectedNumOfProduct<<" został usunięty"<<endl;
                        counterOfElements--;
                    }
                }
                break;
            }
            
            //Wyświetlanie podsumowania z magazynu
            case 5: {
                cout<<endl<<"Podsumowanie"<<endl;       
                if (counterOfElements == 0){
                    cout<<"Magazyn jest pusty"<<endl;
                }else {
                    float totalStockValue = 0; 
                    float highestValue = 0;
                    string highestValueProductName; 
                    int highestValueProductQuantity; 
                    int numOfProduct;
                    float calculatedPrize;

                    for (int i=0; i<counterOfElements; i++){
                            calculatedPrize = quantities[i] * prices[i];
                            totalStockValue = totalStockValue + calculatedPrize;
                            numOfProduct = i+1;
                            //Sprawdzanie czy kolejny produkt jest droższy od poprzedniego - szukanie produktu o największej wartości
                            if (calculatedPrize>highestValue){
                                highestValue = calculatedPrize;
                                highestValueProductName = productNames[i];
                                highestValueProductQuantity = quantities[i];
                            }
                        }
                        //Podsumowanie
                        cout<<"Liczba różnych produktów: "<<counterOfElements<<endl;
                        cout<<"Łączna wartość magazynu: "<<totalStockValue<<" zł"<<endl;
                        cout<<"Produkt o największej wartości: "<<highestValueProductName<<" ("
                            <<highestValueProductQuantity<<" sztuk, "<<highestValue<<" zł)"<<endl;
                }
                break;
            }
                
            //Zakańczanie działania programu
            case 6:
                cout<<"Program zostaje zamknięty"<<endl;
                break;

            //Obsługa błędu wybrania opcji spoza zakresu (1-6)
            default:
                cout<<"Wprowadzono niepoprawną wartość, wprowadź liczbę od 1 do 6"<<endl;
                break;
        };
    }
    return 0;
}