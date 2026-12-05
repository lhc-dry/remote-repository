import java.util.Random;
import java.util.Scanner;

public class GuessNumber {
    public static void main(String[] args) {
        Random random = new Random();
        Scanner scanner = new Scanner(System.in);
        int target = random.nextInt(100) + 1;
        int count = 0;
        System.out.println("猜一个 1~100 的数字：");

        while (true) {
            int guess = scanner.nextInt();
            count++;
            if (guess > target) {
                System.out.println("大了，再试试：");
            } else if (guess < target) {
                System.out.println("小了，再试试：");
            } else {
                System.out.println("猜中了！答案是 " + target + "，共猜了 " + count + " 次。");
                break;
            }
        }
        scanner.close();
    }
}
