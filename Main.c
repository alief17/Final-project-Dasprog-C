#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>   // getch()
#include <windows.h> // warna

typedef struct{
    char kategori[15];
    char nama[51];
    char deskripsi[101];
    int harga;
}barang;

char menu[5][25] = {
    "(T) Tambah Data",
    "(U) Ubah Data",
    "(H) Hapus Data",
    "(L) Tampilkan Data",
    "(K) Keluar"
};

void warna(int kode){//intinya memilih warna 
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), kode);
}

void tampilMenu(int posisi){
    system("cls");
    printf("=== INVENTORY TOKO BANGUNAN ===\n\n");
    for (int i = 0; i < 5; i++){
        if (i == posisi)
            warna(112); 
        printf("  %s\n", menu[i]);
        warna(7);
    }
}

// Mengembalikan nomor menu yang dipilih (0-4)
int pilihMenu( ){
    int posisi = 0, key;
    while (1){
        tampilMenu(posisi);
        key = getch();

        if (key == 0 || key == 224){ // tombol khusus 
            key = getch();
            if (key == 72) //panah atas
                posisi = (posisi - 1 + 5) % 5;
            else if (key == 80) //panah bawah
                posisi = (posisi + 1) % 5;
        }
        else if (key == 13){ //enter
            return posisi;
        }   
        else{
            switch (key){
            case 't':
            case 'T':
                return 0;
            case 'u':
            case 'U':
                return 1;
            case 'h':
            case 'H':
                return 2;
            case 'l':
            case 'L':
                return 3;
            case 'k':
            case 'K':
                return 4;
            }
        }
    }
}

void tambahdata(){
    char kategori[5][15] = {"Semen", "Cat", "Keramik", "Sanitasi", "Elektronik"};
    barang b;
    int k;
    FILE *file = fopen("data.txt", "a");

    if (file == NULL){
        printf("Gagal membuka file!");
        getch();
        return;
    }
    system("cls");
    printf("===== TAMBAH DATA =====\n\n");
    printf("1. Semen\n2. Cat\n3. Keramik\n4. Sanitasi\n5. Elektronik\n0. Batal\n");
    while (1){
        printf("Silahkan pilih kategori 1-5 (0) Untuk membatalkan : ");
        if (scanf("%d", &k) == 1 && (k >= 1 && k <= 5) && getchar() == '\n')break;
        if(!k){
            fclose(file);
            printf("Penambahan data dibatalkan...\n");
            printf("Silahkan tekan tombol manapun...");
            getch();
            return;
        }
        printf("Kategori tidak valid! Masukkan angka 1-5 saja\n");
        while (getchar() != '\n');
    }
    sprintf(b.kategori, "%s", kategori[k - 1]);

    printf("Nama      : ");
    scanf(" %50[^\n]", b.nama);
    while (getchar() != '\n');
    printf("Deskripsi : ");
    scanf(" %100[^\n]", b.deskripsi);
    while (getchar() != '\n');
    while (1){
        printf("Harga     : ");
        if (scanf("%d", &b.harga) == 1 && b.harga >= 0 && getchar() == '\n') break;
        printf("Harga tidak valid! Masukkan angka positif saja\n");
        while (getchar() != '\n');
    }

    fprintf(file, "%s|%s|%s|%d\n", b.kategori, b.nama, b.deskripsi, b.harga);
    fclose(file);
    printf("\nData tersimpan!, Silahkan tekan tombol manapun\n");
    getch();
}

void baca(char *teks){
    teks[0]='\0';
    scanf("%100[^\n]",teks);
    while(getchar() != '\n');
}

void ubahdata(){
    char kategori[5][15] = {"Semen", "Cat", "Keramik", "Sanitasi", "Elektronik"};
    char input[101];
    barang b;
    int k,pilih,no=0;
    FILE *file = fopen("data.txt","r");

    system("cls");
    printf("====EDIT DATA====\n\n");

    if(file == NULL){
        printf("File gagal dibuka atau mungkin file belum dibuat\n");
        printf("\nSilahkan tekan tombol manapun....");
        getch();
        return;
    }
    printf("1. Semen\n2. Cat\n3. Keramik\n4. Sanitasi\n5. Elektronik\n0. Batal\n\n");
    while(1){
        printf("Silahkan masukkan nomor kategori yang mau diubah datanya (0 untuk membatalkan) : ");
        baca(input);
        k = atoi(input);
        if (k >= 1 && k <= 5) break;
        if (strcmp(input, "0") == 0){
            fclose(file);
            printf("Edit data dibatalkan, silahkan tekan tombol manapun.....\n");
            getch();
            return;
        }
        printf("Tolong hanya masukkan angka 1 - 5 saja...\n");
    }
    while (fscanf(file, " %14[^|]|%50[^|]|%100[^|]|%d",b.kategori, b.nama, b.deskripsi, &b.harga) == 4){
        if (strcmp(b.kategori, kategori[k - 1]) == 0){
            no++;
            printf("%d. %s - Rp%d\n", no, b.nama, b.harga);
        }
    }
    while (1){
        printf("Nomor yang mau diubah (Enter = batal) : ");
        baca(input);
        pilih = atoi(input);
        if (input[0] == '\0' || no == 0){
            fclose(file);
            return;
        }
        if (pilih >= 1 && pilih <= no)
            break;
        printf("Nomor tidak valid, silahkan masukkan nomor yang valid....\n");
    }

    FILE *temp = fopen("temp.txt","w");
    if(temp == NULL){
        printf("File gagal dibuka/dibuat..");
        fclose(file);
        return;
    }
    rewind(file);
    no = 0;
    while (fscanf(file, " %14[^|]|%50[^|]|%100[^|]|%d",b.kategori, b.nama, b.deskripsi, &b.harga) == 4){
        if (strcmp(b.kategori, kategori[k - 1]) == 0){
            no++;
            if(no == pilih){
                printf("Nama baru   : ");
                baca(input);
                if(input[0] != '\0')sprintf(b.nama,"%.49s",input);

                printf("Deskripsi baru   : ");
                baca(input);
                if (input[0] != '\0')strcpy(b.deskripsi,input);

                printf("harga baru   : ");
                baca(input);
                if (atoi(input) > 0) b.harga = atoi(input);
            }
        }
        fprintf(temp,"%s|%s|%s|%d\n",b.kategori,b.nama,b.deskripsi,b.harga);
    }
    fclose(file);
    fclose(temp);
    remove("data.txt");
    rename("temp.txt","data.txt");
    printf("\nData berhasil diubah,silahkan tekan tombol manapun....");
    getch();
}

void hapusdata(){
    char input[100];
    int targetDihapus[100];
    int jumlahTarget = 0;
    int noSekarang = 0, Jumlahterhapus =0;

    barang b;
    FILE *file = fopen("data.txt","r");

    system("cls");
    printf("====HAPUS DATA=====\n\n");

    if(file == NULL){
        printf("File gagal dibuka atau mungkin file belum dibuat\n");
        printf("\nSilahkan tekan tombol manapun....");
        getch();
        return;
    }
    while(fscanf(file, " %14[^|]|%50[^|]|%100[^|]|%d",b.kategori, b.nama, b.deskripsi, &b.harga) == 4){
        noSekarang++;
        printf("%d. %s - %s\n",noSekarang,b.kategori,b.nama);
    }
    while(1){
    printf("\nMasukkan nomor yang ingin dihapus (pisahkan dengan , atau ;)\n");
    printf("Contoh: 2,5 atau 1;3;4 (0 untuk batal): ");
    scanf(" %99[^\n]", input);
    while (getchar() != '\n');
    if (strcmp(input, "0") == 0) break;

    char konfirmasi;
    printf("KONFIRMASI : [Y/N]??  ");
    if(scanf(" %c",&konfirmasi)==1){
        while(getchar() != '\n');
        if(konfirmasi == 'Y' || konfirmasi == 'y') break;
        else if (konfirmasi == 'N' || konfirmasi == 'n') printf("\nsilahkan masukkan ulang nomor yang mau dihapus...");
        else printf("Input tidak valid! Tolong ketik Y atau N saja, tanpa huruf lain...");
        }
    }
    
    char *potongan = strtok(input, ",; ");
    while (potongan != NULL){
        int angka = atoi(potongan); // Ubah teks potongan menjadi angka integer
        if (angka > 0 && angka <= noSekarang){
            targetDihapus[jumlahTarget++] = angka;
        }
        potongan = strtok(NULL, ",; "); // Lanjut ke potongan berikutnya
    }

    if(!jumlahTarget){
        printf("\nPenghapusan dibatalkan atau Nomor Tidak Valid....\n");
        printf("Silahkan tekan tombol manapun....");
        fclose(file);
        getch();
        return;
    }

    rewind(file);
    FILE *temp = fopen("temp.txt","w");
    noSekarang = 0;

    if(temp == NULL){
        printf("Gagal membbuat file sementara, Silahkan coba lagi...");
        fclose(temp);
        getch();
        return;
    }

    while (fscanf(file, " %14[^|]|%50[^|]|%100[^|]|%d", b.kategori, b.nama, b.deskripsi, &b.harga) == 4){
        noSekarang++;
        int harus_dihapus = 0;//flag

        for(int i=0;i<jumlahTarget;i++){
            if(noSekarang == targetDihapus[i]){
                harus_dihapus=1;
                break;
            }
        }
        if(!harus_dihapus){
            fprintf(temp,"%s|%s|%s|%d\n", b.kategori, b.nama, b.deskripsi, b.harga);
        }else Jumlahterhapus++;
    }
    
        fclose(file);
        fclose(temp);
        remove("data.txt");
        rename("temp.txt", "data.txt");
        printf("\nBerhasil menghapus %d data!\n", Jumlahterhapus);
        printf("Data berhasil dihapus, silahkan tekan tombol manapun....\n");
        getch();
    }

void tampilkandata(){
    char kategori[5][15] = {"Semen", "Cat", "Keramik", "Sanitasi", "Elektronik"};
    barang b;
    int no,input=0;
    FILE *file = fopen("data.txt","r");

    system("cls");
    printf("======DAFTAR INVENTORY BARANG=======\n");

    if(file == NULL){
        printf("File gagal dibuka atau mungkin file belum dibuat\n");
        printf("\nSilahkan tekan tombol manapun...");
        getch();
        return;
    }

    printf("1. Semen\n2. Cat\n3. Keramik\n4. Sanitasi\n5. Elektronik\n6. Semua Kategori\n");
    while(1){
        printf("Silahkan masukkan nomor kategori yang mau dilihat datanya : ");
        if (scanf("%d", &input) == 1 && (input >= 1 && input <= 6) && getchar() == '\n')break;
        printf("Tolong hanya masukkan angka 1 - 6 saja...\n");
        while (getchar() != '\n');
    }
    for(int i=0;i<5;i++){
        if(input != 6 && input != i + 1) continue;

        no =0;
        printf("\n[%s]\n",kategori[i]);
        rewind(file);

        while (fscanf(file, " %14[^|]|%50[^|]|%100[^|]|%d", b.kategori, b.nama, b.deskripsi, &b.harga) == 4){
            if (strcmp(b.kategori, kategori[i]) == 0){
                no++;
                printf("%d. %s - Rp%d\n", no, b.nama, b.harga);
                printf("    %s\n", b.deskripsi);
            }
        }
        if (!no) printf("Data masih kosong....\n");
    }
    fclose(file);
    printf("\nSilahkan tekan tombol manapun....");
    getch();
}
    int main(){
        int pilihan;
        do{
            pilihan = pilihMenu();
            if (pilihan == 0) tambahdata();
            else if (pilihan == 1) ubahdata();
            else if (pilihan == 2) hapusdata();
            else if (pilihan == 3) tampilkandata();
        } while (pilihan != 4);
}