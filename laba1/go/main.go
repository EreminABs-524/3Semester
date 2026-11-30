package main

import (
	"bufio"
	"flag"
	"os"
	"strings"
	"lab/src"
)

func main() {
	fileFlag := flag.String("file", "file.data", "data file")
	queryFlag := flag.String("query", "", "command")
	flag.Parse()

	database := src.NewDBMS(*fileFlag)
	database.Load()

	if *queryFlag != "" {
		database.Execute(*queryFlag)
		database.Save()
	} else {
		scanner := bufio.NewScanner(os.Stdin)
		for scanner.Scan() {
			line := strings.TrimSpace(scanner.Text())
			if line == "exit" { break }
			if line == "" { continue }
			database.Execute(line)
			database.Save()
		}
	}
}