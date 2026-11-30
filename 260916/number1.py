def negabinary(n):
    if n == 0:
        return "0"
    
    result = ""
    while n != 0:
        remainder = n % -2
        n //= -2

        # Jika yang tersisah negatif, maka perlu disesuaikan
        if remainder < 0:
            # Ditambah 2 agar menjadi 1, karena binner hanya bisa 0 atau 1
            remainder += 2
            # n ditambah 1 agar nilai n tetap seseuai (tidak berubah karena reminder ditambah 2)
            # n = (-2) * quotient - 1
            #   = (-2) * quotient - 2 + 1        (tambah -2 lalu +2, supaya balik ke bentuk sama)
            #   = (-2) * (quotient + 1) 
            n += 1

        result = str(remainder) + result
        
    return result



def main():
    testCase = int(input())
    angka = []
    
    for i in range(testCase):
        n = int(input())
        angka.append(n)

    for j in range(len(angka)):
        print(f"Case #{j + 1}: {negabinary(angka[j])}")

if __name__ == '__main__':
    main()