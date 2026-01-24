#include <iostream>
#include <cmath>
using namespace std;

//funkcje do sprawdzania bledow (wprowadzanie liczb)
int getValidatedInt (string prompt){
    int value;
    cout<<prompt<<endl;

    while (!(cin>>value) || value < 0){
        cout<<"Błąd, musisz wprowadzić poprawną liczbę całkowitą (dodatnia!)"<<endl;
        cin.clear();
        cin.ignore(10000, '\n');
    }
    cin.ignore(10000, '\n');
    return value;
}

float getValidatedFloat(string prompt){
    float value;
    cout<<prompt<<endl;

    while(!(cin>>value) || value < 0.0){
        cout<<"Błąd, musisz wprowadzić poprawną liczbę (dodatnia!)"<<endl;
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
                    getline(cin >> ws, productName);
                    if (productName.empty()){
                        cout<<"Nazwa nie może być pusta"<<endl;
                        break;
                    }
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
                        prices[counterOfElements] = std::round(getValidatedFloat("Podaj cene produktu: ") * 100) / 100;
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
                float calculatedPrice;
                cout<<endl<<"=== Raport magazynu ==="<<endl;    
                if (counterOfElements == 0){
                    cout<<"Magazyn jest pusty"<<endl;
                }else{   
                    for (int i=0; i<counterOfElements; i++){
                            calculatedPrice = quantities[i] * prices[i];
                            numOfProduct = i+1;
                            cout<<numOfProduct<<". Produkt: "<<productNames[i]<<", Ilość: "
                                <<quantities[i]<<", Cena jednostkowa: "<<prices[i]<<" zł, Łączna wartość: "
                                <<calculatedPrice<<" zł"<<endl;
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

                    cout<<"Wybrany produkt to: "<<productNames[selectedNumOfProduct-1]<<", jego ilość to: "
                        <<quantities[selectedNumOfProduct-1]<<", a jego cena to: "<<prices[selectedNumOfProduct-1]<<" zł"<<endl;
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
                        prices[selectedNumOfProduct-1] = std::round(getValidatedFloat("Wprowadź nową cenę: ") * 100) / 100;
                        break;
                    default:
                        break;
                    }
                    cout<<"Produkt po edycji: "<<productNames[selectedNumOfProduct-1]<<", jego ilość to: "
                        <<quantities[selectedNumOfProduct-1]<<", a jego cena to: "<<prices[selectedNumOfProduct-1]<<" zł"<<endl;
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
                    //usuwanie produktu - przechodzenie po elementach listy i nadpisywanie ich kolejnymi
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
                    float calculatedPrice;

                    for (int i=0; i<counterOfElements; i++){
                            calculatedPrice = quantities[i] * prices[i];
                            totalStockValue = totalStockValue + calculatedPrice;
                            numOfProduct = i+1;
                            //sprawdzanie czy kolejny produkt jest droższy od poprzedniego - szukanie produktu o największej wartości
                            if (calculatedPrice>highestValue){
                                highestValue = calculatedPrice;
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
                
            //Koniec działania programu
            case 6:
                cout<<"Program zostaje zamknięty"<<endl;
                break;

            //obsługa błędu wybrania opcji spoza zakresu (1-6)
            default:
                cout<<"Wprowadzono niepoprawną wartość, wprowadź liczbę od 1 do 6"<<endl;
                break;
        };
    }
    return 0;
}