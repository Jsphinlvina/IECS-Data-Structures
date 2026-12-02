import java.util.Scanner;

public class NameCard {
   public static void main(String[] args) {
      Scanner scanner = new Scanner(System.in);

      System.out.print("Please enter your name: ");
      String line = scanner.nextLine();

      String[] words = line.trim().split("\\s+");

      StringBuilder formatted = new StringBuilder();
      StringBuilder initials = new StringBuilder();
      String longest = "";

      for (int i = 0; i < words.length; i++) {
         String w = words[i];
         String fixed = w.substring(0, 1).toUpperCase() + w.substring(1).toLowerCase();

         if (i > 0) {
            formatted.append(" ");
         }
         formatted.append(fixed);

         initials.append(fixed.charAt(0)).append(".");

         if (fixed.length() > longest.length()) { 
            longest = fixed;
         }
      }

      System.out.println("Formatted name: " + formatted);
      System.out.println("Initials: " + initials);
      System.out.println("Longest word: " + longest + " (" + longest.length() + " letters)");

      scanner.close();
   }
}
