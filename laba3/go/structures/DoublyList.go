package structures

import (
	"encoding/binary"
	"os"
	"strconv"
	"strings"
)

type DNode struct {
	Val  string
	Prev *DNode
	Next *DNode
}


type DoublyList struct {
	head *DNode
	tail *DNode
	size int    
}

// NewDoublyList — конструктор
func NewDoublyList() *DoublyList {
	return &DoublyList{}
}

// PushHead — добавление в голову за O(1)
func (l *DoublyList) PushHead(val string) {
	node := &DNode{Val: val, Next: l.head}
	if l.head != nil {
		l.head.Prev = node
	}
	l.head = node
	if l.tail == nil {
		l.tail = node
	}
	l.size++
}

// PushTail — добавление в хвост за O(1)
func (l *DoublyList) PushTail(val string) {
	node := &DNode{Val: val, Prev: l.tail}
	if l.tail != nil {
		l.tail.Next = node
	}
	l.tail = node
	if l.head == nil {
		l.head = node
	}
	l.size++
}

// PushBefore — вставка перед узлом с заданным значением
func (l *DoublyList) PushBefore(ref, val string) bool {
	cur := l.head
	for cur != nil && cur.Val != ref {
		cur = cur.Next
	}
	if cur == nil {
		return false
	}
	node := &DNode{Val: val, Prev: cur.Prev, Next: cur}
	if cur.Prev != nil {
		cur.Prev.Next = node
	} else {
		l.head = node
	}
	cur.Prev = node
	l.size++
	return true
}

// PushAfter — вставка после узла с заданным значением
func (l *DoublyList) PushAfter(ref, val string) bool {
	cur := l.head
	for cur != nil && cur.Val != ref {
		cur = cur.Next
	}
	if cur == nil {
		return false
	}
	node := &DNode{Val: val, Prev: cur, Next: cur.Next}
	if cur.Next != nil {
		cur.Next.Prev = node
	} else {
		l.tail = node
	}
	cur.Next = node
	l.size++
	return true
}

// DelHead — удаление головы за O(1)
func (l *DoublyList) DelHead() bool {
	if l.head == nil {
		return false
	}
	l.head = l.head.Next
	if l.head != nil {
		l.head.Prev = nil
	} else {
		l.tail = nil
	}
	l.size--
	return true
}

// DelTail — удаление хвоста за O(1)
func (l *DoublyList) DelTail() bool {
	if l.tail == nil {
		return false
	}
	l.tail = l.tail.Prev
	if l.tail != nil {
		l.tail.Next = nil
	} else {
		l.head = nil
	}
	l.size--
	return true
}

// DelBefore — удаление узла ПЕРЕД указанным значением
func (l *DoublyList) DelBefore(ref string) bool {
	cur := l.head
	for cur != nil && cur.Val != ref {
		cur = cur.Next
	}
	if cur == nil || cur.Prev == nil {
		return false
	}
	toDelete := cur.Prev
	if toDelete.Prev != nil {
		toDelete.Prev.Next = cur
	} else {
		l.head = cur
	}
	cur.Prev = toDelete.Prev
	l.size--
	return true
}

// DelAfter — удаление узла ПОСЛЕ указанного значения
func (l *DoublyList) DelAfter(ref string) bool {
	cur := l.head
	for cur != nil && cur.Val != ref {
		cur = cur.Next
	}
	if cur == nil || cur.Next == nil {
		return false
	}
	toDelete := cur.Next
	cur.Next = toDelete.Next
	if toDelete.Next != nil {
		toDelete.Next.Prev = cur
	} else {
		l.tail = cur
	}
	l.size--
	return true
}

// DelValue — удаление по значению
func (l *DoublyList) DelValue(val string) bool {
	cur := l.head
	for cur != nil && cur.Val != val {
		cur = cur.Next
	}
	if cur == nil {
		return false
	}
	if cur.Prev != nil {
		cur.Prev.Next = cur.Next
	} else {
		l.head = cur.Next
	}
	if cur.Next != nil {
		cur.Next.Prev = cur.Prev
	} else {
		l.tail = cur.Prev
	}
	l.size--
	return true
}

// GetHead — получить значение головы
func (l *DoublyList) GetHead() string {
	if l.head == nil {
		return "EMPTY"
	}
	return l.head.Val
}

// GetTail — получить значение хвоста
func (l *DoublyList) GetTail() string {
	if l.tail == nil {
		return "EMPTY"
	}
	return l.tail.Val
}

// GetIndex — получение по индексу
func (l *DoublyList) GetIndex(idx int) string {
	if idx < 0 || idx >= l.size {
		return "ERROR"
	}
	cur := l.head
	for i := 0; i < idx; i++ {
		cur = cur.Next
	}
	return cur.Val
}

// Search — поиск по значению
func (l *DoublyList) Search(val string) int {
	cur := l.head
	i := 0
	for cur != nil {
		if cur.Val == val {
			return i
		}
		cur = cur.Next
		i++
	}
	return -1
}

// GetSize — получение размера
func (l *DoublyList) GetSize() int {
	return l.size
}

// Print — вывод с начала
func (l *DoublyList) Print() string {
	var res []string
	for cur := l.head; cur != nil; cur = cur.Next {
		res = append(res, cur.Val)
	}
	return strings.Join(res, " ")
}

// PrintReverse — вывод с конца (уникальная возможность двусвязного списка)
func (l *DoublyList) PrintReverse() string {
	var res []string
	for cur := l.tail; cur != nil; cur = cur.Prev {
		res = append(res, cur.Val)
	}
	return strings.Join(res, " ")
}

// SerializeText — текстовая сериализация
func (l *DoublyList) SerializeText(filename string) error {
	data := strconv.Itoa(l.size) + "\n" + l.Print()
	return os.WriteFile(filename, []byte(data), 0644)
}

// DeserializeText — текстовая десериализация
func (l *DoublyList) DeserializeText(filename string) error {
	data, err := os.ReadFile(filename)
	if err != nil {
		return err
	}
	lines := strings.Split(strings.TrimSpace(string(data)), "\n")
	if len(lines) < 1 {
		return nil
	}
	l.head = nil
	l.tail = nil
	l.size = 0
	if len(lines) == 1 && lines[0] == "0" {
		return nil
	}
	items := strings.Fields(lines[1])
	for _, v := range items {
		l.PushTail(v)
	}
	return nil
}

// SerializeBinary — бинарная сериализация
func (l *DoublyList) SerializeBinary(filename string) error {
	file, err := os.Create(filename)
	if err != nil {
		return err
	}
	defer file.Close()
	binary.Write(file, binary.LittleEndian, int32(l.size))
	for cur := l.head; cur != nil; cur = cur.Next {
		binary.Write(file, binary.LittleEndian, int32(len(cur.Val)))
		file.WriteString(cur.Val)
	}
	return nil
}

// DeserializeBinary — бинарная десериализация
func (l *DoublyList) DeserializeBinary(filename string) error {
	file, err := os.Open(filename)
	if err != nil {
		return err
	}
	defer file.Close()
	var n int32
	binary.Read(file, binary.LittleEndian, &n)
	l.head = nil
	l.tail = nil
	l.size = 0
	for i := int32(0); i < n; i++ {
		var length int32
		binary.Read(file, binary.LittleEndian, &length)
		buf := make([]byte, length)
		file.Read(buf)
		l.PushTail(string(buf))
	}
	return nil
}