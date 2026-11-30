def rabbit(n):
    adult = 0
    young = 1
    
    for gen in range(2, n + 1):
        new_adult = adult + young
        new_young = adult * 2

        adult = new_adult
        young = new_young
    
    return adult + young

def main():
    testCase = int(input())
    
    if testCase < 1 or testCase > 20:
        print("Error!")
        return
    
    print(rabbit(testCase))

if __name__ == '__main__':
    main()