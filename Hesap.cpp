#include "Hesap.h"
#include <sstream>
#include <iomanip>


Hesap::Hesap(int _id , string _adSoyad , double _bakiye) {
    id = _id;
    adSoyad = _adSoyad;
    bakiye = _bakiye;
}

int Hesap::getId(){
    return id;
}

string Hesap::getAdSoyad(){
    return adSoyad;
}

double Hesap::getBakiye(){
    return bakiye;
}

void Hesap::hareketEkle(const string& metin){
     hareketler.push_back(metin);
}


void Hesap::paraYatir(double tutar){
    if (tutar <= 0){
        cout << "Tutar 0'dan büyük olmalı!" << endl;
        return;
    }
    bakiye += tutar;

    ostringstream oss;
    oss << fixed << setprecision(2) << tutar;
    hareketEkle("Para yatırıldı: +" + oss.str() + " TL");
}

bool Hesap::paraCek(double tutar){
    if (tutar <= 0){
        cout << "Tutar 0'dan büyük olmalı!" << endl;
        return false;
    }
    if (tutar > bakiye){
        cout << "Yetersiz bakiye!" << endl;
        return false;
    }
    bakiye -= tutar;
    
    ostringstream oss;
    oss << fixed << setprecision(2) << tutar;
    hareketEkle("Para cekildi: -" + oss.str() + " TL"); 

    return true;
}

void Hesap::bilgileriYaz(){
    cout << "id: " << id
         << "Ad soyad: " << adSoyad
         << "Bakiye: " << fixed << setprecision(2) << bakiye << " TL" << endl;
}


void Hesap::hareketleriYaz(){
    cout << "\n--- Hesap Hareketleri ---\n";
    if(hareketler.empty()){
        cout << "Bu hesap için hareket yok." << endl;
        return;
    }
    for(int i = 0; i < (int)hareketler.size(); i++){
        cout << i+1 << " ) " << hareketler[i] << endl;
    }
}



