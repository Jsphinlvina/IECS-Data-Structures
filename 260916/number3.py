def main():
    search = input().strip()
    n = int(input())

    la = len(search)
    max_count = 0

    for i in range(n):
        B = input().strip()
        lb = len(B)
        count = 0

        for j in range(lb - la + 1):
            match = True
            for k in range(la):
                if B[j + k] != search[k]:
                    match = False
            if match:
                count = count + 1

        if count > max_count:
            max_count = count

    print(max_count)


if __name__ == '__main__': 
    main()  