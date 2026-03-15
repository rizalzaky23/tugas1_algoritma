#include <iostream>
#include <stdlib.h>
#include <stdio.h>
#include <iomanip>
using namespace std;

struct menuRoti
{
    int id;
    char nama[30];
    int harga;
    int stok;
};

struct account{
	char user[20];
	char password[10];
};

struct account userLog[100];
struct menuRoti roti[100];

int kembalikeMain = 0;
char lastNama[30];
int lastQty = 0, lastHarga = 0, lastTotal = 0;
bool adaTransaksi = false;

void pause()
{
    cout << "\n--------------------------------------------" << endl;
    cout << "Tekan Enter untuk melanjutkan...";
    cin.ignore(1000, '\n');
    cin.get();
}

int hitungData(){
	int jumlah = 0;
	
	FILE *menu;
	menu = fopen("roti.txt", "r");
	
	if(menu == NULL){
		cout << "Error Open data!!!" << endl;
		exit(1);
	}
	
	while(jumlah < 100 && fscanf(menu, "%d %s %d %d", &roti[jumlah].id, roti[jumlah].nama, &roti[jumlah].harga, &roti[jumlah].stok) == 4){
        jumlah++;
    }
	fclose(menu);
	return jumlah;
	
	
}
void ascending(){
	int total = hitungData();
	FILE *menu;
	menu = fopen("roti.txt", "r");
	int i =0, j=0;
	if(menu == NULL){
		cout << "Error Open data!!!" << endl;
		exit(1);
	}
	
	while(i < 100 && fscanf(menu, "%d %s %d %d", &roti[i].id, roti[i].nama, &roti[i].harga, &roti[i].stok)!=EOF){
        i++;
    }
	for(i = 0; i < total-1; i++){
		for(j=i+1; j< total;j++){
			if(roti[i].harga > roti[j].harga){
				swap(roti[i], roti[j]);
			}
		}
	}
	cout << "-------------------------------------------------" << endl;
	cout << " ID   | NAMA                 |HARGA    | STOK    |" << endl;
	cout << "-------------------------------------------------" << endl;
	
	for(int h=0; h<total; h++){
		cout << left << "|" << setw(6) << roti[h].id << "|" << setw(21) << roti[h].nama << "|" << setw(9) << roti[h].harga << "|" << setw(11) << roti[h].stok  << "|"<< endl;
	}
	
	
}

void partisi(int kiri, int kanan){
	int i = kiri;
	int j = kanan;
	int pivot = roti[(kiri + kanan) / 2].harga;
	
	do{
		while(roti[i].harga > pivot)i++;
		while (roti[j].harga < pivot) j--;
		
		if (i <= j) {
			swap(roti[i], roti[j]);
            i++;
            j--;
        }
	}while(i<=j);
	
	if (kiri < j) partisi(kiri, j);
    if (i < kanan) partisi(i, kanan);
}


void descending(){
	int total = hitungData();
	int i=0;
	FILE *menu;
	menu = fopen("roti.txt", "r");
	if(menu == NULL){
		cout << "Error Open data!!!" << endl;
		exit(1);
	}
	
	while(i < 100 && fscanf(menu, "%d %s %d %d", &roti[i].id, roti[i].nama, &roti[i].harga, &roti[i].stok)!=EOF){
        i++;
    }
    
	partisi(0, total - 1);
    
    cout << "-------------------------------------------------" << endl;
	cout << " ID   | NAMA                 |HARGA    | STOK    |" << endl;
	cout << "-------------------------------------------------" << endl;
	
	for(int h=0; h<total; h++){
		cout << left << "|" << setw(6) << roti[h].id << "|" << setw(21) << roti[h].nama << "|" << setw(9) << roti[h].harga << "|" << setw(11) << roti[h].stok  << "|"<< endl;
	}
	
	
}

void tambahRoti(){
	system("clear");
	char lanjut;
	int jumlahMenu;
	cout << "============================================" << endl;
    cout << "                MENU INPUT ROTI             " << endl;
    cout << "============================================" << endl;
    cout << "Masuka Jumlah Data Roti : "; cin >> jumlahMenu;
    FILE *menu;
	menu = fopen("roti.txt", "a");
	
	if(menu == NULL){
		cout << "Error Open data!!!" << endl;
		exit(1);
	}
    
    for(int i=0; i<jumlahMenu; i++){
		cout << "ID Roti 	: "; cin >> roti[i].id;
		cout << "Nama Roti 	: ";cin >> roti[i].nama;
		cout << "Harga Roti	: "; cin >> roti[i].harga;
		cout << "Stok Roti 	: "; cin >> roti[i].stok;
		cout << "---------------------------------" << endl;
		
		fprintf(menu, "%d %s %d %d\n", roti[i].id, roti[i].nama, roti[i].harga, roti[i].stok);
	}
    
	fclose(menu);
	cout << "Data Berhasil Disimpan!" << endl;
	do{
		cout << "Lanjut ke program(y/t) : "; cin >> lanjut;
		if(lanjut == 'y' || lanjut == 'Y'){
			kembalikeMain = 0;
            return; 
        } else if (lanjut == 't' || lanjut == 'T') {
			kembalikeMain = 1;
            return;
        }
    } while(lanjut != 'y');
}

void lihatMenu(){
	int metode;
	int total = hitungData();
	cout << "Jumlah Data Roti : " << total << endl;
	cout << "Pilih Metode Lihat : " << endl;
	cout << "1. ASCENDING" << endl;
	cout << "2. DESCENDING" << endl;
	cout << "MASUKAN METODE : ";cin >> metode;
	switch(metode){
		case 1: ascending();
		break;
		case 2: descending();
		break;
		default : cout << "Pilih Menu yang ada" << endl;
	}
	pause();
}

void edit(){
    system("clear");
    int total = hitungData();
    int cariId;
    bool found = false;

    if(total == 0){
        cout << "Tidak ada data yang bisa diubah." << endl;
        pause();
        return;
    }
	cout << "Jumlah Data Roti : " << total << endl;
    cout << "Masukan ID Roti yang ingin diubah : "; cin >> cariId;

    for(int i = 0; i < total; i++){
        if(roti[i].id == cariId){
            found = true;
            cout << "\nData ditemukan! Silakan masukkan data baru:" << endl;
            cout << "Nama Roti  : "; cin >> roti[i].nama;
            cout << "Harga Roti : "; cin >> roti[i].harga;
            cout << "Stok Roti  : "; cin >> roti[i].stok;
            break;
        }
    }

    if(found){
        FILE *menu = fopen("roti.txt", "w"); 
        for(int i = 0; i < total; i++){
            fprintf(menu, "%d %s %d %d\n", roti[i].id, roti[i].nama, roti[i].harga, roti[i].stok);
        }
        fclose(menu);
        cout << "\nData berhasil diperbarui!" << endl;
    } else {
        cout << "\nID tidak ditemukan." << endl;
    }
    
    pause();
}

int hitungBeli(int a, int b){
	int total = hitungData();
	int beli;
	int totalHarga = 0;
	bool found = false;
	for(int i = 0; i < total; i++){
        if(roti[i].id == a){
            found = true;
            beli = i;
            break;
        }
    }
    if(found){
		if(roti[beli].stok >= b){
			roti[beli].stok -= b;
			totalHarga = roti[beli].harga * b;
			
			FILE *menu = fopen("roti.txt", "w");
			for(int j = 0; j < total; j++) {
                fprintf(menu, "%d %s %d %d\n", roti[j].id, roti[j].nama, roti[j].harga, roti[j].stok);
            }
            fclose(menu);
			cout << "Pembelia berhasil, Silahkan ke menu invoice untuk mencetak struk." << endl;
        } else {
            cout << "Maaf, stok roti tidak mencukupi!" << endl;
		}
        
	}
    
	

	return totalHarga;
	
}
int menuBeli(){
	int total = hitungData();
	char lanjut;
	int beliMenu, jumlahBeli;
	lihatMenu();
	cout << "Jumlah Data Roti : " << total << endl;
	cout << "Masukan ID yang ingi dibeli : "; cin >> beliMenu;
	cout << "Masukan jumlah ynag ingin dibeli : "; cin >> jumlahBeli;
	
	int jumlahTotal = hitungBeli(beliMenu, jumlahBeli);
	if(jumlahTotal > 0){
        for(int i = 0; i < total; i++){
            if(roti[i].id == beliMenu){
                strcpy(lastNama, roti[i].nama);
                lastHarga = roti[i].harga;
                break;
            }
        }
        lastQty = jumlahBeli;
        lastTotal = jumlahTotal;
        adaTransaksi = true; // Tandai bahwa struk siap dicetak
    }
	
	do{
		cout << "Lanjut ke program(y/t) : "; 
		cin.ignore();
		cin >> lanjut;
		if(lanjut == 'y' || lanjut == 'Y'){
			kembalikeMain = 0;
            break; 
        } else if (lanjut == 't' || lanjut == 'T') {
			kembalikeMain = 1;
            return -1;
        }
    } while(lanjut != 'y');
	
	return beliMenu;
}
void sequensial(){
	
	system("clear");
    int total = hitungData();
    string cariNama;
    bool found = false;

    if(total == 0){
        cout << "Error, Kesalahan membuka file" << endl;
        pause();
        return;
    }
	cout << "Jumlah Data Roti : " << total << endl;
    cout << "Masukan Nama Roti yang ingin dicari : "; cin >> cariNama;
    
    for(int i = 0; i < total; i++){
        if(roti[i].nama == cariNama){
            found = true;
            
        }
        if(found){
			cout << "Roti Ditemukan!!" << endl;
			cout << "Nama Roti : " <<  roti[i].nama << endl;
			cout << "Harga Roti : " <<  roti[i].harga << endl;
			cout << "Stok Roti : " <<  roti[i].stok << endl;
			break;
		}
    }
    if(!found){
		cout << "Data Tidak ditemukan " << endl;
	}
}

void partisiNama(int kiri, int kanan) {
    int i = kiri, j = kanan;
    char pivot[30];
    strcpy(pivot, roti[(kiri + kanan) / 2].nama);

    do {
        while (strcmp(roti[i].nama, pivot) < 0) i++;
        while (strcmp(roti[j].nama, pivot) > 0) j--;

        if (i <= j) {
            swap(roti[i], roti[j]);
            i++;
            j--;
        }
    } while (i <= j);

    if (kiri < j) partisiNama(kiri, j);
    if (i < kanan) partisiNama(i, kanan);
}

void binnary(){
	int total = hitungData();
    if (total == 0) return;
    
    partisiNama(0, total - 1);
    
    char cariNama[30];
    cout << "Masukan Nama Roti: "; cin >> cariNama;
	int awal = 0, akhir = total - 1, tengah;
    bool found = false;
    
    while (awal <= akhir) {
        tengah = (awal + akhir) / 2;
        
        int hasilCek = strcmp(roti[tengah].nama, cariNama);

        if (hasilCek == 0) {
            found = true;
            cout << "\nRoti Ditemukan!" << endl;
            cout << "Nama    : " << roti[tengah].nama << endl;
            cout << "Harga : " << roti[tengah].harga << endl;
            cout << "Stok  : " << roti[tengah].stok << endl;
            break;
        } 
        else if (hasilCek < 0) { 
            awal = tengah + 1;
        } 
        else { 
            akhir = tengah - 1;
        }
    }
    if (!found) cout << "\nMaaf, Roti '" << cariNama << "' tidak ditemukan." << endl;
}
void cariMenu(){
	char lanjut;
	int pilih;
	cout << "Pilih Metode Cari" << endl;
	cout << "1. Sequential" << endl;
	cout << "2. Binnary " << endl;
	cout << "Masukan Metode : "; cin >> pilih;
	
	switch(pilih){
		case 1 : sequensial();
		break;
		case 2 : binnary();
		break;
		default : cout << "pilihan tidak valid";
		return;
	}
	
	
	do{
		cout << "Lanjut ke program(y/t) : "; cin >> lanjut;
		if(lanjut == 'y' || lanjut == 'Y'){
			kembalikeMain = 0;
            break; 
        } else if (lanjut == 't' || lanjut == 'T') {
			kembalikeMain = 1;
            return;
        }
    } while(lanjut != 'y');
}

void menuInvoice(){
    system("clear");
    char lanjut;
    if(!adaTransaksi){
        cout << "Belum ada transaksi yang dilakukan!" << endl;
    }

    cout << "============================================" << endl;
    cout << "              STRUK PEMBELIAN               " << endl;
    cout << "============================================" << endl;
    cout << "Nama Roti   : " << lastNama << endl;
    cout << "Harga Satuan: Rp " << lastHarga << endl;
    cout << "Jumlah Beli : " << lastQty << " pcs" << endl;
    cout << "--------------------------------------------" << endl;
    cout << "TOTAL BAYAR : Rp " << lastTotal << endl;
    cout << "============================================" << endl;
    cout << "Terima kasih telah berbelanja!" << endl;
    
    do{
		cout << "Lanjut ke program(y/t) : "; cin >> lanjut;
		if(lanjut == 'y' || lanjut == 'Y'){
			kembalikeMain = 0;
            return; 
        } else if (lanjut == 't' || lanjut == 'T') {
			kembalikeMain = 1;
            return;
        }
    } while(lanjut != 'y');
}

void menuKaryawan()
{
	int pilihKaryawan;

    do
    {
        system("clear");
        cout << "============================================" << endl;
        cout << "                 WELCOME BAKER              " << endl;
        cout << "============================================" << endl;
        cout << "1. Tambah Menu Roti" << endl;
        cout << "2. Lihat Menu Roti" << endl;
        cout << "3. Edit Menu Roti" << endl;
        cout << "4. LOGOUT" << endl;
        cout << "Masukan Menu  : ";
        cin >> pilihKaryawan;

        switch(pilihKaryawan){
			case 1: tambahRoti();
			if (kembalikeMain == 1) {
                    kembalikeMain = 0;
                    return;
				}
			break;
			case 2: lihatMenu();
			break;
			case 3: edit();
			break;
            case 4 : cout << "Terimakasih Baker, Selamat Beristirahat :)" << endl;
				pause();
				return;

        }
    }while(pilihKaryawan != 4);
}

void menuPembeli(){
	int pilihBeli;
	do
    {
        system("clear");
        cout << "============================================" << endl;
        cout << "                 WELCOME BUYER	              " << endl;
        cout << "============================================" << endl;
        cout << "1. Cari Roti" << endl;
        cout << "2. Beli Roti" << endl;
        cout << "3. Invoice Roti" << endl;
        cout << "4. LOGOUT" << endl;
        cout << "Masukan Menu  : ";
        cin >> pilihBeli;

        switch(pilihBeli){
			case 1: cariMenu();
			if (kembalikeMain == 1) {
                    kembalikeMain = 0;
                    return;
				}
			break;
			case 2: menuBeli();
			if (kembalikeMain == 1) {
                    kembalikeMain = 0;
                    return;
				}
			break;
			case 3: menuInvoice();
			if (kembalikeMain == 1) {
                    kembalikeMain = 0;
                    return;
				}
            case 4 : cout << "Terimakasih Telah Berberlanja disini, Semoga harimu minggu terus :)" << endl;
				pause();
				return;

        }
    }while(pilihBeli != 4);
}

void menuLogin(){
	system("clear");
	string loginUser, loginPassword;
	
	
	FILE *login;
	login = fopen("login.txt", "r");
	
	if(login == NULL){
		cout << "Error Open data!!!" << endl;
		exit(1);
	}
	cout << "============================================" << endl;
    cout << "                Hallo Karyawan!             " << endl;
    cout << "	  Slikahkan Login Untuk Melanjutkan 	 " << endl;
    cout << "============================================" << endl;
    cout << "Masukan Username : "; cin >> loginUser;
    cout << "Masukan Password : "; cin >> loginPassword;
	
	bool masuk = false;
	int i =0;
	while(fscanf(login, "%s %s", userLog[i].user, userLog[i].password)!=EOF){
		if(loginUser == userLog[i].user && loginPassword == userLog[i].password){
			masuk = true;
			break;
		}
		i++;
	}
	if(masuk){
        menuKaryawan();
    } else {
        cout << "\nUsername atau Password SALAH!" << endl;
		pause();
    }
}
int main()
{
	int pilihMain;
    do
    {
        system("clear");
        cout << "============================================" << endl;
        cout << "       WELCOME TO WARM LOAF BAKERY          " << endl;
        cout << "============================================" << endl;
        cout << "1. Masuk Sebagai Karyawan" << endl;
        cout << "2. Masuk Sebagai Pembeli" << endl;
        cout << "Masukan Menu  : ";
        cin >> pilihMain;

        switch (pilihMain)
        {
        case 1: menuLogin();
        break;
        case 2: menuPembeli();
        break;
        default: cout << "Pilihan Tidak Valid" << endl << "Silahkan Pilih Menu 1 atau 2" << endl;
			pause();
			break;
        }
 
    } while (pilihMain != 0);
}
