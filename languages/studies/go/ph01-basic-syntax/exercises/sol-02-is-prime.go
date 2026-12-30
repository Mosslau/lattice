// exercises/sol-02-is-prime.go —— 练习 2 参考实现：打印 1~100 内全部素数
// 对应 exercises/README.md 练习 2
// 原版环境：Go 1.22.2 darwin/arm64（建议 Go 1.21+）
// 运行：go run sol-02-is-prime.go
package main

import "fmt"

// isPrime 判断 n 是否为素数，只需试除到 √n
func isPrime(n int) bool {
	if n < 2 {
		return false
	}
	for i := 2; i <= n/i; i++ {
		if n%i == 0 {
			return false
		}
	}
	return true
}

func printPrimes(start, end int) {
	fmt.Printf("%d-%d 的素数: ", start, end)
	for i := start; i <= end; i++ {
		if isPrime(i) {
			fmt.Printf("%d ", i)
		}
	}
	fmt.Println()
}

func main() {
	printPrimes(1, 100)
	printPrimes(10, 20)
}
