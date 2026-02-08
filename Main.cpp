#include <iostream>
#include "Main.h"

using namespace std;

void menuyuGoster(){
    cout << "\n* * * * * * * * *\n";
    cout << "*   BANKA MENU  *\n";
    cout << "* * * * * * * * *\n";
    cout << "1-Yeni hesap ekle" << endl;
    cout << "2-Tüm hesapları göster" << endl;
    cout << "3-Para yatır" << endl;
    cout << "4-Para çek" << endl;
    cout << "5-Havale yap" << endl;
    cout << "6-Hesap hareketlerini göster" << endl;
    cout << "7-çıkış" << endl;
}

void hesapEkle(list<Hesap>* lst){
    int id;
    string ad , soyad;
    double bakiye;

    cout << "Hesap id giriniz: " << endl;
    cin >> id;

    cout << "Ad soyad giriniz: " << endl;
    cin >> ad >> soyad;

    cout << "Başlangıç bakiyesi: " << endl;
    cin >> bakiye;

    string adSoyad = ad + " " + soyad;

    Hesap h(id , adSoyad , bakiye);
    lst->push_back(h);

    cout << "Hesap eklendi." << endl;
}

void tumListeyiGoster(list<Hesap>* lst){
    cout << "\n- - - Tüm Hesaplar - - -\n";
    if (lst->empty()){
        cout << "Hiç hesap yok!";
        return;
    }

    list<Hesap>::iterator it;
    for(it = lst->begin(); it != lst->end(); it++){
        it->bilgileriYaz();
    }
}

Hesap* hesapBul(list<Hesap>* lst ,int id){
    list<Hesap>::iterator it;
    for(it = lst->begin(); it != lst->end(); it++){
        if(it->getId() == id){
            return &(*it);
        }
    }
    return NULL;
}

void paraYatir(list<Hesap>* lst){
    int id;
    double tutar;

    cout << "Para yatırılacak hesap id: ";
    cin >> id;

    Hesap* h = hesapBul(lst , id);
    if(h==NULL){
        cout << "Hesap bulunamadı!" << endl;
        return;
    }
    cout << "Yatırılacak tutar: ";
    cin >> tutar;

    h->paraYatir(tutar);
    cout << "Yeni bakiye: " << h->getBakiye() << " TL" << endl;
}

void paraCek(list<Hesap>* lst){
    int id;
    double tutar;

    cout << "Para çekilecek hesap id: ";
    cin >> id;

    Hesap* h = hesapBul(lst , id);
    if(h == NULL){
        cout << "Hesap bulunamadı!" << endl;
        return;
    }

    cout << "Çekilecek tutar: ";
    cin >> tutar;

    bool ok = h->paraCek(tutar);
    if(ok){
        cout << "İşlem başarılı. Yeni bakiye: " << h->getBakiye() << " TL\n";
    } else {
        cout << "Yetersiz bakiye / geçersiz tutar!\n";
    }
}

void havaleYap(list<Hesap>* lst){
    int gonderenId , alanId;
    double tutar;

    cout << "Gönderen hesap id: ";
    cin >> gonderenId;
    cout << "Alıcı hesap id: ";
    cin >> alanId;

    Hesap* gonderen = hesapBul(lst , gonderenId);
    Hesap* alan = hesapBul(lst , alanId);

    if(gonderen == NULL || alan == NULL){
        cout << "Gönderen veya alıcı hesap bulunamadı" << endl;
        return;
    }

    cout << "Havale tutarı: ";
    cin >> tutar;

    if (gonderen->paraCek(tutar)) {
        alan->paraYatir(tutar);
        cout << "Havale başarılı." << endl;
        cout << "Gönderen yeni bakiye: " << gonderen->getBakiye() << " TL" << endl;
        cout << "Alıcı yeni bakiye: " << alan->getBakiye() << " TL" <<endl;
    }
}

void hareketleriGoster(list<Hesap>* lst){
    int id;
    cout << "Hareketleri gösterilecek hesap id: ";
    cin>>id;

    Hesap* h = hesapBul(lst , id);
    if(h == NULL){
        cout << "Hesap bulunamadı!" << endl;
        return;
    }
    h->hareketleriYaz();
}

int main(){
    list<Hesap>* hesapList = new list<Hesap>();

    int secim = 0;

    do{
        menuyuGoster();
        cout << "seçiminiz: ";
        cin >> secim;

        if (secim == 1)
            hesapEkle(hesapList);
        else if (secim == 2)
            tumListeyiGoster(hesapList);
        else if (secim == 3)
            paraYatir(hesapList);
        else if (secim == 4)
            paraCek(hesapList);
        else if (secim == 5)
            havaleYap(hesapList);
        else if (secim == 6)
            hareketleriGoster(hesapList);
        else if (secim == 7)
             break;
        else
            cout << "Hatalı seçim! 1-7s arası değer giriniz." << endl;
    } while(secim != 7);
    
    delete hesapList;
    return 0;
}