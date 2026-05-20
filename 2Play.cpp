#include <iostream>

using namespace std;

struct Lagu {
    char judul[100];
    char penyanyi[100];
    float durasi;
    int tahun;

    Lagu *left;
    Lagu *right;
};

struct QueueNode {
    Lagu *data;
    QueueNode *next;
};

struct StackNode {
    Lagu *data;
    StackNode *next;
};

Lagu *root = NULL;

QueueNode *frontQueue = NULL;
QueueNode *rearQueue = NULL;

StackNode *topHistory = NULL;

int stringLength(char text[]) {
    int i = 0;

    while (text[i] != '\0') {
        i++;
    }

    return i;
}

void copyString(char tujuan[], char sumber[]) {
    int i = 0;

    while (sumber[i] != '\0') {
        tujuan[i] = sumber[i];
        i++;
    }

    tujuan[i] = '\0';
}

int compareString(char a[], char b[]) {
    int i = 0;

    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) {
            return a[i] - b[i];
        }
        i++;
    }

    return a[i] - b[i];
}

void pause() {
    cout << "\n";
    system("pause");
}

Lagu* createLagu(char judul[], char penyanyi[], float durasi, int tahun) {
    Lagu *baru = new Lagu;

    copyString(baru->judul, judul);
    copyString(baru->penyanyi, penyanyi);
    baru->durasi = durasi;
    baru->tahun = tahun;

    baru->left = NULL;
    baru->right = NULL;

    return baru;
}

Lagu* insertLagu(Lagu *node, char judul[], char penyanyi[], float durasi, int tahun) {

    if (node == NULL) {
        return createLagu(judul, penyanyi, durasi, tahun);
    }

    if (compareString(judul, node->judul) < 0) {
        node->left = insertLagu(node->left, judul, penyanyi, durasi, tahun);
    }
    else if (compareString(judul, node->judul) > 0) {
        node->right = insertLagu(node->right, judul, penyanyi, durasi, tahun);
    }

    return node;
}

void tampilHeader() {

    printf("===============================================================================\n");
    printf("%-30s %-25s %-10s %-10s\n",
           "Judul",
           "Penyanyi",
           "Durasi",
           "Tahun");

    printf("===============================================================================\n");
}

void tampilData(Lagu *node) {

    if (node != NULL) {

        printf("%-30s %-25s %-10.2f %-10d\n",
               node->judul,
               node->penyanyi,
               node->durasi,
               node->tahun);
    }
}

void preorder(Lagu *node) {
    if (node != NULL) {
        tampilData(node);
        preorder(node->left);
        preorder(node->right);
    }
}

void inorder(Lagu *node) {
    if (node != NULL) {
        inorder(node->left);
        tampilData(node);
        inorder(node->right);
    }
}

void postorder(Lagu *node) {
    if (node != NULL) {
        postorder(node->left);
        postorder(node->right);
        tampilData(node);
    }
}

Lagu* cariLagu(Lagu *node, char judul[]) {

    if (node == NULL) {
        return NULL;
    }

    if (compareString(judul, node->judul) == 0) {
        return node;
    }

    if (compareString(judul, node->judul) < 0) {
        return cariLagu(node->left, judul);
    }

    return cariLagu(node->right, judul);
}

void enqueuePlaylist(Lagu *lagu) {

    QueueNode *baru = new QueueNode;

    baru->data = lagu;
    baru->next = NULL;

    if (frontQueue == NULL) {
        frontQueue = rearQueue = baru;
    }
    else {
        rearQueue->next = baru;
        rearQueue = baru;
    }
}

void tampilPlaylist() {

    if (frontQueue == NULL) {
        cout << "\nPlaylist kosong!\n";
        return;
    }

    QueueNode *temp = frontQueue;

    tampilHeader();

    while (temp != NULL) {
        tampilData(temp->data);
        temp = temp->next;
    }
}

void pushHistory(Lagu *lagu) {

    StackNode *baru = new StackNode;

    baru->data = lagu;
    baru->next = topHistory;

    topHistory = baru;
}

void tampilHistory() {

    if (topHistory == NULL) {
        cout << "\nBelum ada riwayat lagu!\n";
        return;
    }

    StackNode *temp = topHistory;

    tampilHeader();

    while (temp != NULL) {
        tampilData(temp->data);
        temp = temp->next;
    }
}

void putarPlaylist() {

    if (frontQueue == NULL) {
        cout << "\nPlaylist kosong!\n";
        return;
    }

    int pilih;

    while (frontQueue != NULL) {

        cout << "\n===================================\n";
        cout << "Sedang Memutar:\n";
        cout << frontQueue->data->judul << " - ";
        cout << frontQueue->data->penyanyi << "\n";
        cout << "===================================\n";

        pushHistory(frontQueue->data);

        cout << "\n1. Lagu Berikutnya\n";
        cout << "2. Stop Playlist\n";
        cout << "Pilih : ";
        cin >> pilih;

        QueueNode *hapus = frontQueue;

        frontQueue = frontQueue->next;

        if (frontQueue == NULL) {
            rearQueue = NULL;
        }

        delete hapus;

        if (pilih == 2) {
            break;
        }
    }
}

void replayJumlah(Lagu *lagu) {

    int jumlah;

    cout << "\nBerapa kali replay : ";
    cin >> jumlah;

    cout << "\nMemutar lagu...\n";

    for (int i = 1; i <= jumlah; i++) {

        cout << i << ". ";
        cout << lagu->judul << " - ";
        cout << lagu->penyanyi << "\n";

        pushHistory(lagu);
    }
}

void replayMenit(Lagu *lagu) {

    int menit;

    cout << "\nPutar selama berapa menit : ";
    cin >> menit;

    int totalReplay = menit / lagu->durasi;

    if (totalReplay <= 0) {
        totalReplay = 1;
    }

    cout << "\nLagu diputar sebanyak ";
    cout << totalReplay << " kali\n";

    for (int i = 1; i <= totalReplay; i++) {

        cout << i << ". ";
        cout << lagu->judul << " - ";
        cout << lagu->penyanyi << "\n";

        pushHistory(lagu);
    }
}

Lagu* cariMin(Lagu *node) {

    Lagu *current = node;

    while (current && current->left != NULL) {
        current = current->left;
    }

    return current;
}

Lagu* hapusLagu(Lagu *root, char judul[]) {

    if (root == NULL) {
        return root;
    }

    if (compareString(judul, root->judul) < 0) {
        root->left = hapusLagu(root->left, judul);
    }

    else if (compareString(judul, root->judul) > 0) {
        root->right = hapusLagu(root->right, judul);
    }

    else {

        if (root->left == NULL) {

            Lagu *temp = root->right;
            delete root;
            return temp;
        }

        else if (root->right == NULL) {

            Lagu *temp = root->left;
            delete root;
            return temp;
        }

        Lagu *temp = cariMin(root->right);

        copyString(root->judul, temp->judul);
        copyString(root->penyanyi, temp->penyanyi);

        root->durasi = temp->durasi;
        root->tahun = temp->tahun;

        root->right = hapusLagu(root->right, temp->judul);
    }

    return root;
}

void menuTambahLagu() {

    char judul[100];
    char penyanyi[100];
    float durasi;
    int tahun;

    cin.ignore();

    cout << "\nJudul Lagu   : ";
    cin.getline(judul, 100);

    cout << "Penyanyi     : ";
    cin.getline(penyanyi, 100);

    cout << "Durasi Lagu  : ";
    cin >> durasi;

    cout << "Tahun Terbit : ";
    cin >> tahun;

    root = insertLagu(root, judul, penyanyi, durasi, tahun);

    cout << "\nLagu berhasil ditambahkan!\n";
}

void menuTampilLagu() {

    if (root == NULL) {
        cout << "\nBelum ada lagu!\n";
        return;
    }

    int pilih;

    cout << "\n=== METODE TAMPIL ===\n";
    cout << "1. Preorder\n";
    cout << "2. Inorder\n";
    cout << "3. Postorder\n";
    cout << "Pilih : ";
    cin >> pilih;

    cout << "\n";

    tampilHeader();

    if (pilih == 1) {
        preorder(root);
    }
    else if (pilih == 2) {
        inorder(root);
    }
    else if (pilih == 3) {
        postorder(root);
    }
    else {
        cout << "\nPilihan tidak valid!\n";
    }
}

void menuCariLagu() {

    char judul[100];

    cin.ignore();

    cout << "\nMasukkan Judul Lagu : ";
    cin.getline(judul, 100);

    Lagu *hasil = cariLagu(root, judul);

    if (hasil == NULL) {
        cout << "\nLagu tidak ditemukan!\n";
    }
    else {

        cout << "\n=== DATA LAGU ===\n";

        cout << "Judul    : " << hasil->judul << "\n";
        cout << "Penyanyi : " << hasil->penyanyi << "\n";
        cout << "Durasi   : " << hasil->durasi << "\n";
        cout << "Tahun    : " << hasil->tahun << "\n";
    }
}

void menuTambahPlaylist() {

    char judul[100];

    cin.ignore();

    cout << "\nMasukkan Judul Lagu : ";
    cin.getline(judul, 100);

    Lagu *hasil = cariLagu(root, judul);

    if (hasil == NULL) {
        cout << "\nLagu tidak ditemukan!\n";
    }
    else {

        enqueuePlaylist(hasil);

        cout << "\nLagu berhasil ditambahkan ke playlist!\n";
    }
}

void menuReplay() {

    char judul[100];

    cin.ignore();

    cout << "\nMasukkan Judul Lagu : ";
    cin.getline(judul, 100);

    Lagu *hasil = cariLagu(root, judul);

    if (hasil == NULL) {

        cout << "\nLagu tidak ditemukan!\n";
        return;
    }

    int pilih;

    cout << "\n=== MODE REPLAY ===\n";
    cout << "1. Replay berdasarkan jumlah\n";
    cout << "2. Replay berdasarkan menit\n";
    cout << "Pilih : ";
    cin >> pilih;

    if (pilih == 1) {
        replayJumlah(hasil);
    }
    else if (pilih == 2) {
        replayMenit(hasil);
    }
    else {
        cout << "\nPilihan tidak valid!\n";
    }
}

void menuHapusLagu() {

    char judul[100];

    cin.ignore();

    cout << "\nMasukkan Judul Lagu : ";
    cin.getline(judul, 100);

    Lagu *cek = cariLagu(root, judul);

    if (cek == NULL) {

        cout << "\nLagu tidak ditemukan!\n";
        return;
    }

    root = hapusLagu(root, judul);

    cout << "\nLagu berhasil dihapus!\n";
}

int main() {

    int menu;

    do {

        cout << "\n";
        cout << "=========== 2PLAY ===========\n";
        cout << "1. Tambah Lagu\n";
        cout << "2. Tampil Daftar Lagu\n";
        cout << "3. Cari Lagu\n";
        cout << "4. Tambah Lagu ke Playlist\n";
        cout << "5. Lihat Playlist\n";
        cout << "6. Putar Playlist\n";
        cout << "7. Replay Lagu\n";
        cout << "8. Riwayat Lagu\n";
        cout << "9. Hapus Lagu\n";
        cout << "10. Keluar\n";
        cout << "Pilih Menu : ";
        cin >> menu;

        switch(menu) {

            case 1:
                menuTambahLagu();
                pause();
                break;

            case 2:
                menuTampilLagu();
                pause();
                break;

            case 3:
                menuCariLagu();
                pause();
                break;

            case 4:
                menuTambahPlaylist();
                pause();
                break;

            case 5:
                tampilPlaylist();
                pause();
                break;

            case 6:
                putarPlaylist();
                pause();
                break;

            case 7:
                menuReplay();
                pause();
                break;

            case 8:
                tampilHistory();
                pause();
                break;

            case 9:
                menuHapusLagu();
                pause();
                break;

            case 10:
                cout << "\nTerima kasih telah menggunakan program.\n";
                break;

            default:
                cout << "\nMenu tidak valid!\n";
                pause();
        }

    } while (menu != 10);

    return 0;
}
