public class RewardPoints {
    public static void main(String[] args) {
        final int BONUS_POINTS = 20;
        int points = 100;

        points+= BONUS_POINTS;
        System.out.println("After bonus: " + points);

        points -= 15;
        System.out.println("After subtracting: " + points);

        points *= 2;
        System.out.println("After doubling: " + points);

        points /= 3;
        System.out.println("After dividing by 3: " + points);

        points %= 10;
        System.out.println("After remainder by 10: " + points);

        points++;
        System.out.println("After increment: " + points);

        points--;
        System.out.println("After decrement once: " + points);

        int a = 5;
        int postfixResult = a++;

        int b = 5;
        int prefixResult = ++b;

        System.out.println("a: " +a);
        System.out.println("postfixResult" + postfixResult);
        System.out.println("b: " + b);
        System.out.println("prefixResult" + prefixResult);
    }
}
