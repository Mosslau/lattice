// exercises/sol-03-guessing-game.rs —— 猜数字游戏：loop + match + 解析失败不 panic
// 原版环境：rustc 1.92.0
// 编译：rustc sol-03-guessing-game.rs -o sol03
// 运行：./sol03   （或管道喂入：echo 42 | ./sol03）

use std::cmp::Ordering;
use std::io;

fn main() {
    println!("猜数字（1-100）！");

    let secret = 42; // 固定答案；随机数属于后续阶段（rand crate）

    loop {
        println!("请输入你的猜测：");

        let mut guess = String::new();
        match io::stdin().read_line(&mut guess) {
            Ok(0) => break, // EOF 与读到一个空行不同
            Ok(_) => {}
            Err(err) => {
                eprintln!("读取输入失败: {}", err);
                break;
            }
        }

        // 解析失败提示后继续，不 panic——用 match 处理 Result
        let guess: i32 = match guess.trim().parse() {
            Ok(n) => n,
            Err(_) => {
                println!("请输入数字");
                continue;
            }
        };

        match guess.cmp(&secret) {
            Ordering::Less => println!("太小！"),
            Ordering::Greater => println!("太大！"),
            Ordering::Equal => {
                println!("猜对了！");
                break;
            }
        }
    }
}
