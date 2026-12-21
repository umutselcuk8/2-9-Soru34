/*
 * BMT103 Dönem Projesi - Soru 19.34
 * "Bunu mu demek istediniz?" programı
 *
 * Klavyeden girilen kelime, words.txt dosyasındaki kelimelerle
 * karşılaştırılır ve en çok benzeyen kelime, benzerlik oranıyla
 * birlikte öneri olarak ekrana yazdırılır.
 */

#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_KELIME 1000   // Sözlükte en fazla tutulacak kelime sayısı
#define MAX_UZUNLUK 50    // Bir kelimenin en fazla uzunluğu

// Sözlükteki her kelimeyi ve aranan kelimeye benzerlik oranını tutan yapı
struct Kelime {
    char metin[MAX_UZUNLUK];
    double oran;
};

// Fonksiyon prototipleri
double similar_text(const char *aranan, const char *dogru);
int sozlukOku(const char *dosyaAdi, struct Kelime *sozluk);
struct Kelime *enBenzeriBul(struct Kelime *sozluk, int adet, const char *aranan);

int main(void) {
    struct Kelime sozluk[MAX_KELIME];   // Dosyadan okunan kelimeler (struct dizisi)
    char aranan[MAX_UZUNLUK];           // Kullanıcının girdiği kelime
    int adet;                           // Sözlükteki kelime sayısı
    struct Kelime *oneri;               // En benzer kelimeyi gösteren pointer

    // words.txt dosyasındaki kelimeleri diziye oku
    adet = sozlukOku("words.txt", sozluk);
    if (adet < 0) {
        printf("words.txt dosyasi acilamadi!\n");
        return 1;
    }

    printf("Search: ");
    scanf("%49s", aranan);

    // Sözlükte en çok benzeyen kelimeyi bul
    oneri = enBenzeriBul(sozluk, adet, aranan);

    // Hiç benzeyen kelime yoksa fonksiyon NULL döndürür
    if (oneri == NULL) {
        printf("No matching\n");
    } else {
        printf("Did you mean? %s (%.2f)\n", oneri->metin, oneri->oran);
    }

    return 0;
}

/*
 * İki kelimenin benzerlik oranını döndürür.
 * Aynı sırada eşleşen harf sayısı, doğru kelimenin harf sayısına bölünür.
 * Büyük/küçük harf farkı dikkate alınmaz (Bak ile bag'ın b harfi eşleşir).
 */
double similar_text(const char *aranan, const char *dogru) {
    int eslesen = 0;
    int i;
    int dogruUzunluk = strlen(dogru);

    if (dogruUzunluk == 0) {
        return 0.0;
    }

    // İki kelimeden kısa olan bitene kadar harfleri sırayla karşılaştır
    for (i = 0; aranan[i] != '\0' && dogru[i] != '\0'; i++) {
        if (tolower((unsigned char)aranan[i]) == tolower((unsigned char)dogru[i])) {
            eslesen++;   // aynı sıradaki harfler eşleşti
        }
    }

    // int / int bölmesi 0 vermesin diye double'a çevrilir
    return (double)eslesen / dogruUzunluk;
}

/*
 * Dosyadaki kelimeleri pointer ile verilen struct dizisine okur.
 * Okunan kelime sayısını, dosya açılamazsa -1 döndürür.
 */
int sozlukOku(const char *dosyaAdi, struct Kelime *sozluk) {
    FILE *dosya;
    int adet = 0;

    dosya = fopen(dosyaAdi, "r");
    if (dosya == NULL) {
        return -1;
    }

    // Dosya bitene ya da dizi dolana kadar kelime oku
    while (adet < MAX_KELIME && fscanf(dosya, "%49s", (sozluk + adet)->metin) == 1) {
        (sozluk + adet)->oran = 0.0;
        adet++;
    }

    fclose(dosya);   // dosya ile işimiz bitti
    return adet;
}

/*
 * Her kelimenin benzerlik oranını hesaplar ve en yüksek oranlı
 * kelimenin adresini döndürür. Hiçbir kelime benzemiyorsa NULL döner.
 * Oranı eşit kelimelerden ilk bulunan önerilir.
 */
struct Kelime *enBenzeriBul(struct Kelime *sozluk, int adet, const char *aranan) {
    struct Kelime *enIyi = NULL;
    struct Kelime *p;

    // Pointer ile dizinin başından sonuna kadar ilerle
    for (p = sozluk; p < sozluk + adet; p++) {
        p->oran = similar_text(aranan, p->metin);

        if (p->oran > 0.0 && (enIyi == NULL || p->oran > enIyi->oran)) {
            enIyi = p;   // şimdiye kadarki en benzer kelime
        }
    }

    return enIyi;   // bulunamadıysa NULL döner
}