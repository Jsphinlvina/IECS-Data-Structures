import random

max_row = 40
max_col = 20
min_row = 2
min_col = 2
max_iteration_max = 50000

def move(m, n, ibug, jbug, seed, grid):
    imove = [-1,-1,-1,0,0,1,1,1]
    jmove = [-1,0,1,-1,1,-1,0,1]
    
    random.seed(seed)
    grid[ibug][jbug] = 1
    
    visited = 1
    iteration = 0
    
    while visited < m * n and iteration < max_iteration_max:
        arah = random.randint(0, 7)
        new_row = ibug + imove[arah]
        new_col = jbug + jmove[arah]
        
        if new_row < 0 or new_row >= m or new_col < 0 or new_col >= n:
            continue
        
        ibug, jbug = new_row, new_col
        
        if grid[ibug][jbug] == 0:
            visited += 1
        
        grid[ibug][jbug] += 1
        iteration += 1

    return grid
        

def count_total_moves(m, n, grid):
    total = 0
    for i in range(m):
        for j in range(n):
            total += grid[i][j]
    return total

def main():
    m = int(input())
    n = int(input())
    ibug = int(input())
    jbug = int(input())
    seed = int(input())
    
    if m < min_row or m > max_row or n < min_col or n > max_col:
        print("Error: invalid map size!")
        
    if ibug < 0 or ibug >= m or jbug < 0 or jbug >= n:
        print("Error invalid bug position!")
        
    grid = [[0] * n for _ in range(m)]
    
    result_grid = move(m, n, ibug, jbug, seed, grid)
    total_moves = count_total_moves(m, n, result_grid)

    print(f"Total number of legal moves: {total_moves}")

    for i in range(m):
        for j in range(n):
            print(f"{result_grid[i][j]:5d}", end="")
        print()


if __name__ == '__main__':
    main()