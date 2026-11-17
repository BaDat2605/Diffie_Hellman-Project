# Diffie_Hellman-Project
Project 01 (Lab 01) of Introduction to Cryptography

## Build file
1. chạy `make clean`
2. chạy `make`
note: đảm bảo chương trình chính nằm trong /src/main.cpp

sau khi dùng lệnh `make`, file binary sẽ được tạo ra trong /bin

## Kiểm tra và đo thời gian

Chạy toàn bộ test số nguyên lớn, modulo, PRNG và Miller–Rabin:

```bash
make test
```

Đo 10 lần tìm safe prime 512 bit bằng `check_safe_prime`:

```bash
make bin/benchmark_safe_prime
./bin/benchmark_safe_prime 10
```

Gọi `uint512_t p = generate_safe_prime();` (khai báo trong
`src/rabin_miller.h`) để sinh safe prime đúng 512 bit. Hàm sinh ứng viên
ngẫu nhiên và gọi `check_safe_prime(p)` đến khi đạt yêu cầu.
Có thể truyền `&attempts` với biến `uint64_t` để đếm số ứng viên đã thử.
Kiểu `uint512_t` hiện tại chưa hỗ trợ số lớn hơn 512 bit.

Thời gian bao gồm khởi tạo PRNG, sinh ứng viên và kiểm tra cả `p` lẫn
`(p - 1) / 2`; không bao gồm biên dịch hay in kết quả. Kiểm tra các số lớn
dùng 32 vòng Miller–Rabin cho mỗi số (nguyên tố xác suất).

`prng_next_u512(ctx)` trả về số 512 bit chưa ép bit cao nhất.
`prng_next_t_bits(ctx, t)` trả về số có đúng `t` bit (`t = 0` trả về 0,
`t > 512` được giới hạn ở 512). `main` hiện là chương trình minh họa
PRNG dùng seed cố định, chưa phải luồng trao đổi khóa Diffie–Hellman.

