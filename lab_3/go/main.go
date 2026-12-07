package main

import (
	"lab3/data_structures"
	"os"
)

func main() {
	arr1 := data_structures.NewArray()
	arr1.PushBack("Apple")
	arr1.PushBack("Banana")

	binOut, _ := os.Create("arr.bin")
	arr1.SaveBin(binOut)
	binOut.Close()

	txtOut, _ := os.Create("arr.txt")
	arr1.SaveText(txtOut)
	txtOut.Close()

	arr2 := data_structures.NewArray()
	binIn, _ := os.Open("arr.bin")
	arr2.LoadBin(binIn)
	binIn.Close()
	arr2.Read(os.Stdout)

	arr3 := data_structures.NewArray()
	txtIn, _ := os.Open("arr.txt")
	arr3.LoadText(txtIn)
	txtIn.Close()
	arr3.Read(os.Stdout)
}

//go test ./...
//go run main.go
// go test -coverprofile=coverage.out ./...
// go tool cover -html=coverage.out -o coverage.html
