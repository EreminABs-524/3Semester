package structures

import (
	"os"
	"strconv"
	"strings"
)

type StackNode struct {
	Val  string
	Next *StackNode
}

type Stack struct {
	Head *StackNode
	Size int
}

func NewStack() *Stack {
	return &Stack{}
}

func (s *Stack) Push(val string) {
	s.Head = &StackNode{Val: val, Next: s.Head}
	s.Size++ // <-- Увеличиваем счетчик
}

func (s *Stack) Pop() string {
	if s.Head == nil {
		return "EMPTY"
	}
	v := s.Head.Val
	s.Head = s.Head.Next
	s.Size--
	return v
}

func (s *Stack) Top() string {
	if s.Head == nil {
		return "EMPTY"
	}
	return s.Head.Val
}

func (s *Stack) IsEmpty() bool {
	return s.Head == nil
}

func (s *Stack) Save() string {
	var parts []string
	cur := s.Head
	for cur != nil {
		parts = append([]string{cur.Val}, parts...)
		cur = cur.Next
	}
	return strconv.Itoa(len(parts)) + " " + strings.Join(parts, " ")
}

func (s *Stack) Load(tokens []string) {
	s.Head = nil
	s.Size = 0 // <-- Сбрасываем счетчик перед загрузкой
	for i := len(tokens) - 1; i >= 0; i-- {
		s.Push(tokens[i])
	}
}

func (s *Stack) SerializeText(filename string) error {
	data := s.Save()
	return writeToFile(filename, data)
}

func (s *Stack) DeserializeText(filename string) error {
	data, err := readFromFile(filename)
	if err != nil {
		return err
	}
	fields := strings.Fields(data)
	if len(fields) == 0 {
		return nil
	}
	n, _ := strconv.Atoi(fields[0])
	s.Load(fields[1 : 1+n])
	return nil
}

func (s *Stack) SerializeBinary(filename string) error {
	return s.SerializeText(filename)
}

func (s *Stack) DeserializeBinary(filename string) error {
	return s.DeserializeText(filename)
}

// Вспомогательные функции для работы с файлами
func writeToFile(filename, data string) error {
	return os.WriteFile(filename, []byte(data), 0644)
}

func readFromFile(filename string) (string, error) {
	data, err := os.ReadFile(filename)
	if err != nil {
		return "", err
	}
	return strings.TrimSpace(string(data)), nil
}