#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

int main() {
    const char *filename = "uji_berkas_so.dat";

    // 1. Membuka / membuat berkas dengan izin rw-r--r-- (0644)
    int fd = open(filename, O_CREAT | O_RDWR | O_TRUNC, 0644);
    if (fd < 0) {
        perror("open");
        return 1;
    }

    // 2. Menulis header data di offset awal (Byte 0)
    const char *header = "HEADER_SISTEM_OPERASI_2026";
    write(fd, header, strlen(header));

    // 3. Direct Access: Melompat ke offset 1.048.576 (1 MB) menggunakan lseek()
    off_t pos = lseek(fd, 1024 * 1024, SEEK_SET);
    if (pos == (off_t)-1) {
        perror("lseek");
        close(fd);
        return 1;
    }

    const char *footer = "DATA_PADA_OFFSET_1MB";
    write(fd, footer, strlen(footer));

    // 4. Membaca kembali data pada offset 1 MB
    char buffer[64] = {0};
    lseek(fd, 1024 * 1024, SEEK_SET);
    ssize_t n_read = read(fd, buffer, strlen(footer));
    close(fd);

    // 5. Mengambil metadata struktur i-node berkas menggunakan stat()
    struct stat info;
    if (stat(filename, &info) == 0) {
        printf("=== Metadata i-node Berkas '%s' ===\n", filename);
        printf("Nomor i-node (st_ino)     : %lu\n", (unsigned long)info.st_ino);
        printf("Ukuran Logis (st_size)    : %ld byte\n", (long)info.st_size);
        printf("Alokasi Fisik (st_blocks) : %ld blok (512B) = %ld byte\n",
               (long)info.st_blocks, (long)info.st_blocks * 512);
        printf("Jumlah Hard Link (st_nlink): %lu\n", (unsigned long)info.st_nlink);
        printf("Data Terbaca (%zd byte)   : %s\n", n_read, buffer);
    }

    return 0;
}
