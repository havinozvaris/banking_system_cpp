#pragma once
#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Hesap {
    private:
    int id;
    string adSoyad;
    double bakiye;
    vector<string> hareketler;

    void hareketEkle(const string& metin);

    public:
    Hesap(int _id , string _adSoyad , double _bakiye);

    int getId();
    string getAdSoyad();
    double getBakiye();

    void paraYatir(double tutar);
    bool paraCek(double tutar);

    
    void hareketleriYaz();
    void bilgileriYaz();
};