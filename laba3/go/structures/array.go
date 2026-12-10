package structures

import (
	"encoding/binary"
	"os"
	"strconv"
	"strings"
)

type Array struct {
	items []string
}

func NewArray() *Array {
	return &Array{items: make([]string, 0)}
}

func (a *Array) Push(val string) {
	a.items = append(a.items, val)
}

func (a *Array) Insert(idx int, val string) bool {
	if idx < 0 || idx > len(a.items) {
		return false
	}
	a.items = append(a.items[:idx], append([]string{val}, a.items[idx:]...)...)
	return true
}

func (a *Array) Del(idx int) bool {
	if idx < 0 || idx >= len(a.items) {
		return false
	}
	a.items = append(a.items[:idx], a.items[idx+1:]...)
	return true
}

func (a *Array) Get(idx int) string {
	if idx < 0 || idx >= len(a.items) {
		return "ERROR"
	}
	return a.items[idx]
}

func (a *Array) Len() int {
	return len(a.items)
}

func (a *Array) Replace(idx int, val string) bool {
	if idx < 0 || idx >= len(a.items) {
		return false
	}
	a.items[idx] = val
	return true
}

func (a *Array) SerializeText(filename string) error {
	data := strconv.Itoa(len(a.items)) + "\n" + strings.Join(a.items, "\n")
	return os.WriteFile(filename, []byte(data), 0644)
}

func (a *Array) DeserializeText(filename string) error {
	data, err := os.ReadFile(filename)
	if err != nil {
		return err
	}
	lines := strings.Split(strings.TrimSpace(string(data)), "\n")
	n, _ := strconv.Atoi(lines[0])
	a.items = make([]string, n)
	for i := 0; i < n; i++ {
		a.items[i] = lines[i+1]
	}
	return nil
}

func (a *Array) SerializeBinary(filename string) error {
	file, err := os.Create(filename)
	if err != nil {
		return err
	}
	defer file.Close()
	binary.Write(file, binary.LittleEndian, int32(len(a.items)))
	for _, item := range a.items {
		binary.Write(file, binary.LittleEndian, int32(len(item)))
		file.WriteString(item)
	}
	return nil
}

func (a *Array) DeserializeBinary(filename string) error {
	file, err := os.Open(filename)
	if err != nil {
		return err
	}
	defer file.Close()
	var n int32
	binary.Read(file, binary.LittleEndian, &n)
	a.items = make([]string, n)
	for i := int32(0); i < n; i++ {
		var length int32
		binary.Read(file, binary.LittleEndian, &length)
		buf := make([]byte, length)
		file.Read(buf)
		a.items[i] = string(buf)
	}
	return nil
}