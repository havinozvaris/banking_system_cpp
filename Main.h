#pragma once
#include <list>
#include "Hesap.h"

void menuyuGoster();

void hesapEkle(list<Hesap>* lst);
void tumListeyiGoster(list<Hesap>* lst);
Hesap* hesapBul(list<Hesap>* lst , int id);

void paraYatir(list<Hesap>* lst);
void paraCek(list<Hesap>* lst);
void havaleYap(list<Hesap>* lst);