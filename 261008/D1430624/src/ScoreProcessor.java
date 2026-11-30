public class ScoreProcessor {
    public static void main(String[] args) {
        int[] scores = {85, -1, 92, 78, 105, 88};
        int total = 0;
        int validCount = 0;

        for (int score : scores) {
            if (score < 0){
                continue;
            }
            if (score > 100) {
                break;
            }
            total += score;
            validCount++;
            System.out.println("Accepted score: " + score);
        }

        System.out.println("Total: " + total);
        System.out.println("Valid count: " + validCount);
    }
}
