# Bunu mu demek istediniz?

BMT103 Algoritma ve Programlamaya Giriş dersi dönem projesi. Kitaptaki Dosyalar konusunun 19.34 numaralı sorusunu çözdük.

Program, yanlış yazılan bir kelimeyi words.txt dosyasındaki kelimelerle karşılaştırıyor ve en çok benzeyen kelimeyi benzerlik oranıyla birlikte öneriyor. Hiçbir kelimeye benzemiyorsa "No matching" yazıyor.

Benzerlik oranı şöyle hesaplanıyor: iki kelimenin aynı sıradaki harfleri karşılaştırılıyor, eşleşen harf sayısı sözlükteki kelimenin harf sayısına bölünüyor. Büyük küçük harf farkına bakılmıyor.

## Dosyalar

- `main.c`: programın kodu
- `words.txt`: sözlük, her satırda bir kelime var
- `CMakeLists.txt`: CLion proje ayarı, words.txt dosyasını programın çalıştığı klasöre otomatik kopyalıyor

## Nasıl çalıştırılır

CLion ile klasörü File > Open ile açıp Run butonuna basmak yeterli.

Terminalden çalıştırmak için:

```
gcc main.c -o soru34
./soru34
```

Programın words.txt ile aynı klasörde çalıştırılması gerekiyor.

## Örnek çalışma

```
Search: Bak
Did you mean? bag (0.67)
```

```
Search: üzüm
No matching
```

```
Search: OLVEYS
Did you mean? always (0.50)
```

## Grup

- Şube: 2
- Grup no: 9
- Üyeler:
-     24181616758 Umut Selçuk
-     24181616759 Recep Baş