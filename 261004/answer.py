def main():
    while True:
        data = input().split()
        n = int(data[0])
        m = int(data[1])

        if n == 0 and m == 0:
            break

        p = int(data[2])

        # Hitung J(n): nomor (0-based) yang selamat, hitungan mulai dari 0
        res = 0                          # J(1) = 0
        for i in range(2, n + 1):
            res = (res + m) % i          # J(i) = (J(i-1) + m) mod i

        # Geser sesuai p, lalu ubah ke nomor 1-based
        print((res + p - 1) % n + 1)
    return


if __name__ == '__main__':
    main()