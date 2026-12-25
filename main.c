#include <windows.h>
#include <stdio.h>
#include <string.h>

#define JUMLAH 5
#define JUMLAHI 6
static const char *menu[JUMLAH] = {"Tambah Data", "Ubah Data", "Hapus Data", "Tampilkan Data", "Keluar"};
static const char *item[JUMLAHI] = {"Semen", "Cat", "Keramik", "Sanitasi", "Elektronik", "Kembali"};

#define BARIS_AWAL 3
#define KOLOM_AWAL 4
#define BARIS_AKHIR 11
#define LEBAR 140

static HANDLE hOut, hIn;
static DWORD modeLama, modeMenu;

static void pindah(int x, int y) {
    COORD c = {(SHORT)x, (SHORT)y};
    SetConsoleCursorPosition(hOut, c);
}

static void refreshMenu(void){
    DWORD n;
    for(int y = 0; y<BARIS_AKHIR; y++){
        COORD c = {0, (SHORT)y};
        FillConsoleOutputCharacterA(hOut, ' ', LEBAR, c, &n);
    }
    pindah(0, 0);
}

static void refreshBawah(void){
    DWORD n;
    for(int y = BARIS_AKHIR; y<BARIS_AKHIR + 50; y++){
        COORD c = {0, (SHORT)y};
        FillConsoleOutputCharacterA(hOut, ' ', LEBAR, c, &n);
    }
    pindah(0, 0);
}

static void hapusBaris(int y){
    DWORD n;
    COORD c = {0, (SHORT)y};
    FillConsoleOutputCharacterA(hOut, ' ', LEBAR, c, &n);
}

static void bersihStdin(void){
    int c;
    while((c = getchar()) != '\n' && c != EOF){}
}

static void bersihkan(void) {
    CONSOLE_SCREEN_BUFFER_INFO info;
    COORD awal = {0, 0};
    DWORD n;
    GetConsoleScreenBufferInfo(hOut, &info);
    DWORD ukuran = info.dwSize.X * info.dwSize.Y;
    FillConsoleOutputCharacterA(hOut, ' ', ukuran, awal, &n);
    pindah(0, 0);
}

static void gambar(int pilih, char *arr[], int check) {
    if(check == -1){
        refreshMenu();
        pindah(2, 1);{printf("=== MENU UTAMA ===");}

        for (int i = 0; i < JUMLAH; i++) {
            pindah(KOLOM_AWAL, BARIS_AWAL + i);
            if(i == pilih){
                printf(">%s<", arr[i]);
            }
            else{
                printf(" %s ", arr[i]);
            }
        }
        pindah(2, 9);
        printf("Panah atas/bawah: pindah | Enter/klik: pilih | T: Tambah | U: Ubah | H: Hapus | K: Keluar");
        fflush(stdout);
    }
    else{
        refreshMenu();
        pindah(2, 1);{printf("=== %s ===", menu[check]);}

        for (int i = 0; i < JUMLAHI; i++) {
            pindah(KOLOM_AWAL, BARIS_AWAL + i);
            if(i == pilih){
                printf(">%s<", arr[i]);
            }
            else{
                printf(" %s ", arr[i]);
            }
        }
        pindah(2, 10);
        printf("Panah atas/bawah: pindah | Enter/klik: pilih | K: Kembali");
        fflush(stdout);
    }
}

void tambah(char file[]){
    SetConsoleMode(hIn, modeLama);
    CONSOLE_CURSOR_INFO a = {1, TRUE};
    SetConsoleCursorInfo(hOut, &a);
    refreshBawah();

    FILE *fptr;
    fptr = fopen(file, "a");

    if(fptr == NULL){
        pindah(2, 12);
        printf("Error saat membuka file.");
        return;
    }

    char nama[50], desc[200];
    int harga, len = 51;

    while(len > 50){
        pindah(2, 12);
        printf("Nama Menu: ");
        fgets(nama, sizeof(nama), stdin);

        len = strlen(nama);
        if(len > 50){pindah(2, 13);printf("Terlalu Panjang (maks 50 huruf)");}
    }
    hapusBaris(13);
    nama[strcspn(nama, "\n")] = '\0';

    len = 201;
    while(len > 200){
        pindah(2, 13);
        printf("Deskripsi Menu: ");
        fgets(desc, sizeof(desc), stdin);

        len = strlen(desc);
        if(len > 200){pindah(2, 14);printf("Terlalu panjang (maks 200 huruf)");}
    }
    hapusBaris(14);
    desc[strcspn(desc, "\n")] = '\0';

    pindah(2, 14);
    printf("Harga Menu: ");
    while(scanf("%d", &harga) != 1){
        bersihStdin();
        pindah(2, 15);printf("Input tidak bisa diterima. Coba ulang.");
        pindah(2, 14);printf("Harga Menu: ");
    }
    bersihStdin();
    hapusBaris(15);

    fprintf(fptr,"%s|%s|%d\n", nama, desc, harga);

    fclose(fptr);

    pindah(2, 15);printf("Penambahan berhasil! %s", file);

    a.bVisible = FALSE;
    SetConsoleCursorInfo(hOut, &a);
    SetConsoleMode(hIn, modeMenu);
}

void ganti(char file[]){
    SetConsoleMode(hIn, modeLama);
    CONSOLE_CURSOR_INFO a = {1, TRUE};
    SetConsoleCursorInfo(hOut, &a);
    refreshBawah();

    FILE *fptr, *temp;
    fptr = fopen(file, "r");
    temp = fopen("temp.txt", "w");

    if(fptr == NULL || temp == NULL){
        pindah(2, 12);
        printf("Error saat membuka file.");
        return;
    }

    char nama[50], desc[200], namaGanti[50];
    int harga, len = 51;

    while(len > 50){
        pindah(2, 12);
        printf("Nama Menu yang Diubah: ");
        fgets(namaGanti, sizeof(namaGanti), stdin);

        len = strlen(namaGanti);
        if(len > 50){pindah(2, 13);printf("Terlalu Panjang (maks 50 huruf)");}
    }
    hapusBaris(13);
    namaGanti[strcspn(namaGanti, "\n")] = '\0';

    len = 51;
    while(len > 50){
        pindah(2, 13);
        printf("Nama Menu Baru: ");
        fgets(nama, sizeof(nama), stdin);

        len = strlen(nama);
        if(len > 50){pindah(2, 14);printf("Terlalu Panjang (maks 50 huruf)");}
    }
    hapusBaris(14);
    nama[strcspn(nama, "\n")] = '\0';

    len = 201;
    while(len > 200){
        pindah(2, 14);
        printf("Deskripsi Menu: ");
        fgets(desc, sizeof(desc), stdin);

        len = strlen(desc);
        if(len > 200){pindah(2, 15);printf("Terlalu panjang (maks 200 huruf)");}
    }
    hapusBaris(15);
    desc[strcspn(desc, "\n")] = '\0';

    pindah(2, 15);
    printf("Harga Menu: ");
    while(scanf("%d", &harga) != 1){
        bersihStdin();
        pindah(2, 16);printf("Input tidak bisa diterima. Coba ulang.");
        pindah(2, 15);printf("Harga Menu: ");
    }
    bersihStdin();
    hapusBaris(16);

    char buffer[500];
    int found = 0;
    while(fgets(buffer, sizeof(buffer), fptr) != NULL){
        int pnama = strlen(namaGanti);
        if(strncmp(buffer, namaGanti, pnama) == 0 && buffer[pnama] == '|'){
            found = 1;
            fprintf(temp,"%s|%s|%d\n", nama, desc, harga);
        }
        else{
            fprintf(temp,buffer);
        }
    }

    fclose(fptr);
    fclose(temp);

    pindah(2, 16);
    if(found == 0){
        printf("Nama menu yang ingin diubah tidak ditemukan.");
        remove("temp.txt");
    }
    else{
        printf("Menu telah diubah!");
        remove(file);
        rename("temp.txt", file);
    }
    a.bVisible = FALSE;
    SetConsoleCursorInfo(hOut, &a);
    SetConsoleMode(hIn, modeMenu);
}

void hapus(char file[]){
    SetConsoleMode(hIn, modeLama);
    CONSOLE_CURSOR_INFO a = {1, TRUE};
    SetConsoleCursorInfo(hOut, &a);
    refreshBawah();

    FILE *fptr, *temp;
    fptr = fopen(file, "r");
    temp = fopen("temp.txt", "w");

    if(fptr == NULL || temp == NULL){
        pindah(2, 12);
        printf("Error saat membuka file.");
        return;
    }

    char namaHapus[50];
    int harga, len = 51;

    while(len > 50){
        pindah(2, 12);
        printf("Nama Menu yang Dihapus: ");
        fgets(namaHapus, sizeof(namaHapus), stdin);

        len = strlen(namaHapus);
        if(len > 50){pindah(2, 13);printf("Terlalu Panjang (maks 50 huruf)");}
    }
    hapusBaris(13);
    namaHapus[strcspn(namaHapus, "\n")] = '\0';

    char buffer[500];
    int found = 0;
    while(fgets(buffer, sizeof(buffer), fptr) != NULL){
        int pnama = strlen(namaHapus);
        if(strncmp(buffer, namaHapus, pnama) == 0 && buffer[pnama] == '|'){
            found = 1;
        }
        else{
            fprintf(temp,buffer);
        }
    }

    fclose(fptr);
    fclose(temp);

    pindah(2, 13);
    if(found == 0){
        printf("Nama menu yang ingin dihapus tidak ditemukan.");
        remove("temp.txt");
    }
    else{
        printf("Menu telah dihapus!");
        remove(file);
        rename("temp.txt", file);
    }

    a.bVisible = FALSE;
    SetConsoleCursorInfo(hOut, &a);
    SetConsoleMode(hIn, modeMenu);
}

void isiFile(char file[]){
    FILE *fptr;
    fptr = fopen(file, "r");

    if(fptr == NULL){
        printf("Tidak menemukan file");
        return;
    }

    char buffer[1000];
    while(fgets(buffer, sizeof(buffer), fptr) != NULL){
        char nama[50], desc[200];
        int harga;
        sscanf(buffer, "%[^|]|%[^|]|%d", nama, desc, &harga);
        printf("\nNama: %s\nDeskripsi: %s\nHarga: %d\n", nama, desc, harga);
    }

    fclose(fptr);
}

void tampilkan(void) {
    bersihkan();

    pindah(0, 0);
    for(int i = 0; i<JUMLAHI-1; i++){
        char namaFile[20];
        strcpy(namaFile, item[i]);
        strcat(namaFile, ".txt");

        printf("--------------------------\n%s\n--------------------------\n", item[i]);
        isiFile(namaFile);
        printf("\n");
    }
}

int main(void) {
    hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    hIn  = GetStdHandle(STD_INPUT_HANDLE);

    GetConsoleMode(hIn, &modeLama);
    modeMenu = ENABLE_EXTENDED_FLAGS | ENABLE_MOUSE_INPUT | ENABLE_WINDOW_INPUT;
    SetConsoleMode(hIn, modeMenu);

    CONSOLE_CURSOR_INFO kursor = {1, FALSE};
    SetConsoleCursorInfo(hOut, &kursor);

    int pilih = 0, jalan = 1, check = -1;
    gambar(pilih, menu, check);

    while (jalan) {
        INPUT_RECORD rec;
        DWORD jumlah;
        if (!ReadConsoleInput(hIn, &rec, 1, &jumlah)) break;

        int eksekusi = -1;
        int ubah = 0;
        check = -1;

        if (rec.EventType == KEY_EVENT && rec.Event.KeyEvent.bKeyDown) {
            switch (rec.Event.KeyEvent.wVirtualKeyCode) {
                case VK_UP:
                    pilih = (pilih + JUMLAH - 1) % JUMLAH; ubah = 1; break;
                case VK_DOWN:
                    pilih = (pilih + 1) % JUMLAH; ubah = 1; break;
                case VK_RETURN:
                    eksekusi = pilih; break;
                case 'T':
                    eksekusi = 0; break;
                case 'U':
                    eksekusi = 1; break;
                case 'H':
                    eksekusi = 2; break;
                case 'L':
                    eksekusi = 3; break;
                case 'K':
                    jalan = 0; break;
            }
        }
        else if (rec.EventType == MOUSE_EVENT) {
            MOUSE_EVENT_RECORD m = rec.Event.MouseEvent;
            for (int i = 0; i < JUMLAH; i++) {
                int lebar = (int)strlen(menu[i]) + 2;
                if (m.dwMousePosition.Y == BARIS_AWAL + i &&
                    m.dwMousePosition.X >= KOLOM_AWAL &&
                    m.dwMousePosition.X <  KOLOM_AWAL + lebar) {
                    if (pilih != i) { pilih = i; ubah = 1; }
                    // dwEventFlags == 0 berarti tombol ditekan/dilepas (bukan gerak)
                    if (m.dwEventFlags == 0 &&
                        (m.dwButtonState & FROM_LEFT_1ST_BUTTON_PRESSED))
                        eksekusi = i;
                }
            }
        }

        if (ubah) gambar(pilih, menu, check);

        if (eksekusi != -1){
            if (eksekusi == JUMLAH - 1){
                jalan = 0;
            }
            else if (eksekusi == 3){
                tampilkan();
                printf("--------------------------\n");
                printf("Enter: Quit");

                while(ReadConsoleInput(hIn, &rec, 1, &jumlah)){
                    if(rec.EventType == KEY_EVENT && rec.Event.KeyEvent.bKeyDown && rec.Event.KeyEvent.wVirtualKeyCode == VK_RETURN){
                        break;
                    }
                }

                bersihkan();
                gambar(pilih, menu, -1);
            }
            else{
                int jalan2 = 1;
                check = eksekusi;
                pilih = 0;
                while(jalan2){
                    if (!ReadConsoleInput(hIn, &rec, 1, &jumlah)) break;

                    ubah = 0, eksekusi = -1;
                    gambar(pilih, item, check);
                    if (rec.EventType == KEY_EVENT && rec.Event.KeyEvent.bKeyDown) {
                        switch (rec.Event.KeyEvent.wVirtualKeyCode) {
                            case VK_UP:
                                pilih = (pilih + JUMLAHI - 1) % JUMLAHI; ubah = 1; break;
                            case VK_DOWN:
                                pilih = (pilih + 1) % JUMLAHI; ubah = 1; break;
                            case VK_RETURN:
                                eksekusi = pilih; break;
                            case 'K':
                                jalan2 = 0; break;
                        }
                    }
                    else if (rec.EventType == MOUSE_EVENT) {
                        MOUSE_EVENT_RECORD m = rec.Event.MouseEvent;
                        for (int i = 0; i < JUMLAHI; i++) {
                            int lebar = (int)strlen(menu[i]) + 2;
                            if (m.dwMousePosition.Y == BARIS_AWAL + i &&
                                m.dwMousePosition.X >= KOLOM_AWAL &&
                                m.dwMousePosition.X <  KOLOM_AWAL + lebar) {
                                if (pilih != i) { pilih = i; ubah = 1; }
                                // dwEventFlags == 0 berarti tombol ditekan/dilepas (bukan gerak)
                                if (m.dwEventFlags == 0 &&
                                    (m.dwButtonState & FROM_LEFT_1ST_BUTTON_PRESSED))
                                    eksekusi = i;
                            }
                        }
                    }

                    if(ubah){gambar(pilih, item, check);}

                    if(eksekusi != -1){
                        if(eksekusi == JUMLAHI -1){
                            jalan2 = 0; check = -1; pilih = 0;
                            gambar(pilih, menu, check);
                            break;
                        }
                        else{
                            char namaFile[20];
                            strcpy(namaFile, item[eksekusi]);
                            strcat(namaFile, ".txt");

                            switch(check){
                                case 0:
                                    tambah(namaFile);
                                    break;
                                case 1:
                                    ganti(namaFile);
                                    break;
                                case 2:
                                    hapus(namaFile);
                                    break;
                                }
                        }
                    }
                }
            }
        }
    }

    kursor.bVisible = TRUE;
    SetConsoleCursorInfo(hOut, &kursor);
    SetConsoleMode(hIn, modeLama);
    bersihkan();
    return 0;
}
