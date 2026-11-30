// Java menggunakan OOP -> Object Oriented Programming
// Object adalah benda nyata yand dibuat dari cetakan itu sendiri. Dari satu class kamu bisa membuat banyak object
// Class adalah cetakan atau rancangan. Ia menjelaskan benda jenis ini punya data apa dan bisa melakukan apa. Class sendiri belum menjadi benda.

// Manggil Scanner class
import java.util.Scanner;


public class PrimeNumberChecker {
   public static void main(String[] args) {
      // Membuat pembaca input dari pengguna
      Scanner scanner = new Scanner(System.in);

      // Scanner = model
      // scanner = nama variable -> karena dimasukkan class didalamnya maka dia jadi object
      // new Scanner(System.in) = membuat object baru dari class Scanner
      // System.in = input dari keyboard

      char choice;

      do {
         System.out.print("Enter an integer: ");
         int number = scanner.nextInt();
         boolean isPrime = true;

         if (number < 2) {
               isPrime = false;
         } else {
               for (int divisor = 2; divisor < number; divisor++) {
                  if (number % divisor == 0) {
                     isPrime = false;
                     break;
                  }
               }
         }

         if (isPrime) {
               System.out.println(number + " is prime.");
         } else {
               System.out.println(number + " is not prime.");
         }

         System.out.print("Check another number? (y/n): ");
         choice = scanner.next().charAt(0);
      } while (choice == 'y' || choice == 'Y');
      
      System.out.println("Program finished.");
      scanner.close();
   }
}
