# Otel Rezervasyon Sistemi (C11)

Konsol tabanlı, düz metin dosyalarıyla çalışan modüler bir otel rezervasyon uygulamasıdır.

## Klasör Yapısı

- `include/` : Başlık dosyaları (`models.h`, `file_manager.h`, `hotel_service.h`, `menu.h`)
- `src/`     : Kaynak kodlar (`models.c`, `file_manager.c`, `hotel_service.c`, `menu.c`, `main.c`)
- `data/`    : Kalıcı veri dosyaları (`odalar.txt`, `musteriler.txt`, `rezervasyonlar.txt`)
- `tests/`   : İş kuralları için birim test dosyası (`test_service.c`)

## Derleme ve Çalıştırma

```bash
make
./build/otel_rezervasyon
```

Birim testleri çalıştırmak için:

```bash
make test
```

## Windows'ta Derleme (MinGW / GCC)

```bash
gcc -std=c11 -Wall -Wextra -Iinclude src/*.c -o otel_rezervasyon.exe
otel_rezervasyon.exe
```

Not: Veri dosyaları `|` ayıracıyla saklanır ve kayıtlar programın çalıştırıldığı klasördeki `data/` dizininde tutulur.
