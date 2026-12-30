// project/GradeStats.java —— ph01 阶段项目：成绩统计工具
// 需求：录入多个成绩，统计平均分、最高分、最低分和等级分布（A/B/C/D/F）
// 原版环境：OpenJDK 17.0.16（建议 JDK 17+）
// 编译：javac GradeStats.java
// 运行：java GradeStats   （交互式，先输入成绩个数，再逐个输入 0~100 的成绩）
import java.util.Scanner;

public class GradeStats {
    // 非整数要先消费掉，否则下一轮仍会读到同一个错误标记。
    private static Integer readNumber(Scanner scanner, String prompt, int min, int max) {
        while (true) {
            System.out.print(prompt);
            if (!scanner.hasNext()) {
                System.out.println("输入结束，录入未完成。");
                return null;
            }
            if (!scanner.hasNextInt()) {
                scanner.next();
                System.out.println("请输入整数");
                continue;
            }
            int value = scanner.nextInt();
            if (value >= min && value <= max) return value;
            System.out.printf("请输入 %d~%d 之间的整数%n", min, max);
        }
    }

    public static void main(String[] args) {
        // 保存每项成绩前先检查人数，避免空数组或过大的数组。
        final int maxCount = 100_000;
        int[] scores;
        int count;
        try (Scanner scanner = new Scanner(System.in)) {
            Integer size = readNumber(scanner, "要录入多少个成绩？ ", 1, maxCount);
            if (size == null) return;
            count = size;
            scores = new int[count];
            for (int i = 0; i < count; i++) {
                String prompt = "第 " + (i + 1) + " 个成绩 (0-100): ";
                Integer score = readNumber(scanner, prompt, 0, 100);
                if (score == null) return;
                scores[i] = score;
            }
        }

        // 一次循环同时求出和、最大值、最小值
        int sum = 0, max = scores[0], min = scores[0];
        for (int s : scores) {
            sum += s;
            if (s > max) max = s;
            if (s < min) min = s;
        }
        double avg = (double) sum / count;  // 强转 double，避免整数除法截断

        // 等级分布：gradeCounts[0]=A, [1]=B, [2]=C, [3]=D, [4]=F
        int[] gradeCounts = new int[5];
        for (int s : scores) {
            int index = switch (s / 10) {
                case 9, 10 -> 0;  // 90~100 为 A
                case 8 -> 1;
                case 7 -> 2;
                case 6 -> 3;
                default -> 4;     // 0~59 为 F
            };
            gradeCounts[index]++;
        }

        System.out.println("\n===== 成绩统计 =====");
        System.out.printf("人数: %d%n", count);
        System.out.printf("平均分: %.2f%n", avg);
        System.out.printf("最高分: %d%n", max);
        System.out.printf("最低分: %d%n", min);
        char[] grades = {'A', 'B', 'C', 'D', 'F'};
        for (int i = 0; i < grades.length; i++) {
            System.out.printf("%c 等级: %d 人%n", grades[i], gradeCounts[i]);
        }
    }
}
