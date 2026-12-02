import java.util.Scanner;

public class HourGlass {
   public static void main(String[] args) {
      Scanner scanner = new Scanner(System.in);

      System.out.print("Please enter the height of the hourglass (0-10): ");
      int n = scanner.nextInt();

      if (n < 0 || n > 10) {
         System.out.println("Invalid input. Please enter a height between 0 and 10.");
      } else if (n == 0) {
         System.out.println("Height is 0, unable to display the hourglass.");
      } else {
         // Bagian atas: segitiga terbalik, dari n baris turun sampai 1 baris
         for (int i = n; i >= 1; i--) {
               for (int s = 0; s < n - i; s++) {
                  System.out.print(" ");
               }
               for (int k = 0; k < 2 * i - 1; k++) {
                  System.out.print("*");
               }
               System.out.println();
         }

         // Bagian bawah: segitiga tegak, mulai dari 2 (baris 1 bintang tidak diulang)
         for (int i = 2; i <= n; i++) {
               for (int s = 0; s < n - i; s++) {
                  System.out.print(" ");
               }
               for (int k = 0; k < 2 * i - 1; k++) {
                  System.out.print("*");
               }
               System.out.println();
         }
      }

      scanner.close();
   }
}
