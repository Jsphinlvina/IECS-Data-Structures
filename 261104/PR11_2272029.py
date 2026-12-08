# File : PR11_2272029.py
# Nama penulis : Josephine Alvina Luwia

# info = menyimpan elemen terdepan dari list (var int)
# right = berisi reference ke anak kanan (var boolean)
# left = berisi reference ke anak kiri (var boolean)
class BSTNode:
    def __init__(self, info: int):
        self.info = info
        self.right = None
        self.left = None


class BinarySearchTree:
    # root = menyimpan referensi akar
    def __init__(self):
        self.root = None

    # data = menyimpan info yang akan dimasukkan (var BSTNode)
    # x = mencari posisi akhir (var BSTNode)
    def insert(self, info: int) -> None:
        data = BSTNode(info)
        if not self.root:
            self.root = data
        else:
            x = self.root
            while x:
                if x.info >= data.info:
                    if not x.left:
                        x.left = data
                        break
                    x = x.left
                else:
                    if not x.right:
                        x.right = data
                        break
                    x = x.right

    # cur = info saat ini (var BSTNode)
    def printInorder(self, cur):
        if cur:
            self.printInorder(cur.left)
            print(cur.info, end=" ")
            self.printInorder(cur.right)

    def show(self):
        self.printInorder(self.root)

# num = angka yang dimasukkan (var int)
# n = menyimpan class BinarySearchTree
# m = pilihan menu (var int)
def main():
    n = BinarySearchTree()
    print('Menu:\n1. Insert\n2.Print')
    m = int(input('Pilihan : '))
    while m != 0:
        match m:
            # Insert
            case 1:
                num = input('Angka yang dimasukkan: ')
                n.insert(int(num))
                print(f'{num} berhasil dimasukkan')
            case 2:
                print('Hasil: ', end=" ")
                n.show()
                print()
        m = int(input('Pilihan : '))


if __name__ == '__main__':
    main()
