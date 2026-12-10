package structures_test

import (
	"os"
	"testing"

	"github.com/stretchr/testify/assert"
	"lab3/structures"
)

// --- Тесты для PushAfter двусвязного списка ---
func TestDoublyList_PushAfterMiddle(t *testing.T) {
	list := structures.NewDoublyList()
	list.PushTail("A")
	list.PushTail("B")
	list.PushTail("C")

	ok := list.PushAfter("B", "X")
	assert.True(t, ok)
	assert.Equal(t, 4, list.GetSize())
	assert.Equal(t, "X", list.GetIndex(2))
	// Проверяем двусвязность: после X должен идти C
	assert.Equal(t, "C", list.GetIndex(3))
}

func TestDoublyList_PushAfterTail(t *testing.T) {
	list := structures.NewDoublyList()
	list.PushTail("A")
	list.PushTail("B")

	ok := list.PushAfter("B", "Y")
	assert.True(t, ok)
	assert.Equal(t, "Y", list.GetTail())
	assert.Equal(t, 3, list.GetSize())
}

func TestDoublyList_PushAfterNotFound(t *testing.T) {
	list := structures.NewDoublyList()
	list.PushTail("A")
	ok := list.PushAfter("Z", "X")
	assert.False(t, ok)
	assert.Equal(t, 1, list.GetSize())
}

func TestDoublyList_PushAfterEmpty(t *testing.T) {
	list := structures.NewDoublyList()
	ok := list.PushAfter("A", "X")
	assert.False(t, ok)
}

// --- Тесты для DelHead двусвязного списка ---
func TestDoublyList_DelHead(t *testing.T) {
	list := structures.NewDoublyList()
	list.PushTail("A")
	list.PushTail("B")
	list.PushTail("C")

	ok := list.DelHead()
	assert.True(t, ok)
	assert.Equal(t, 2, list.GetSize())
	assert.Equal(t, "B", list.GetHead())
	// Проверяем, что у новой головы нет prev
}

func TestDoublyList_DelHeadSingle(t *testing.T) {
	list := structures.NewDoublyList()
	list.PushTail("A")
	ok := list.DelHead()
	assert.True(t, ok)
	assert.Equal(t, 0, list.GetSize())
	assert.Equal(t, "EMPTY", list.GetHead())
	assert.Equal(t, "EMPTY", list.GetTail())
}

func TestDoublyList_DelHeadEmpty(t *testing.T) {
	list := structures.NewDoublyList()
	ok := list.DelHead()
	assert.False(t, ok)
}

// --- Тесты для DelTail двусвязного списка ---
func TestDoublyList_DelTail(t *testing.T) {
	list := structures.NewDoublyList()
	list.PushTail("A")
	list.PushTail("B")
	list.PushTail("C")

	ok := list.DelTail()
	assert.True(t, ok)
	assert.Equal(t, 2, list.GetSize())
	assert.Equal(t, "B", list.GetTail())
}

func TestDoublyList_DelTailSingle(t *testing.T) {
	list := structures.NewDoublyList()
	list.PushTail("A")
	ok := list.DelTail()
	assert.True(t, ok)
	assert.Equal(t, 0, list.GetSize())
}

func TestDoublyList_DelTailEmpty(t *testing.T) {
	list := structures.NewDoublyList()
	ok := list.DelTail()
	assert.False(t, ok)
}

// --- Тесты для сериализации DoublyList ---
func TestDoublyList_SerializeTextRoundTrip(t *testing.T) {
	list1 := structures.NewDoublyList()
	list1.PushTail("1")
	list1.PushTail("2")
	list1.PushTail("3")

	err := list1.SerializeText("test_dlist.txt")
	assert.NoError(t, err)

	list2 := structures.NewDoublyList()
	err = list2.DeserializeText("test_dlist.txt")
	assert.NoError(t, err)
	assert.Equal(t, 3, list2.GetSize())
	assert.Equal(t, "1", list2.GetHead())
	assert.Equal(t, "3", list2.GetTail())

	os.Remove("test_dlist.txt")
}

func TestDoublyList_SerializeBinaryRoundTrip(t *testing.T) {
	list1 := structures.NewDoublyList()
	list1.PushTail("x")
	list1.PushTail("y")

	err := list1.SerializeBinary("test_dlist.bin")
	assert.NoError(t, err)

	list2 := structures.NewDoublyList()
	err = list2.DeserializeBinary("test_dlist.bin")
	assert.NoError(t, err)
	assert.Equal(t, 2, list2.GetSize())
	assert.Equal(t, "x", list2.GetHead())
	assert.Equal(t, "y", list2.GetTail())

	os.Remove("test_dlist.bin")
}
// --- DelBefore: обычный случай (удаляется узел в середине) ---
func TestDoublyList_DelBeforeMiddle(t *testing.T) {
	list := structures.NewDoublyList()
	list.PushTail("A")
	list.PushTail("B")
	list.PushTail("C")
	list.PushTail("D")

	ok := list.DelBefore("C") // удаляет "B"
	assert.True(t, ok)
	assert.Equal(t, 3, list.GetSize())
	assert.Equal(t, "A", list.GetIndex(0))
	assert.Equal(t, "C", list.GetIndex(1))
	assert.Equal(t, "D", list.GetIndex(2))
}

// --- DelBefore: удаление головы (toDelete.Prev == nil) ---
func TestDoublyList_DelBeforeHead(t *testing.T) {
	list := structures.NewDoublyList()
	list.PushTail("A")
	list.PushTail("B")

	ok := list.DelBefore("B") // удаляет "A" (голову)
	assert.True(t, ok)
	assert.Equal(t, 1, list.GetSize())
	assert.Equal(t, "B", list.GetHead())
	assert.Equal(t, "B", list.GetTail())
}

// --- DelBefore: элемент не найден (cur == nil) ---
func TestDoublyList_DelBeforeNotFound(t *testing.T) {
	list := structures.NewDoublyList()
	list.PushTail("A")

	ok := list.DelBefore("Z")
	assert.False(t, ok)
	assert.Equal(t, 1, list.GetSize())
}

// --- DelBefore: элемент — голова (cur.Prev == nil) ---
func TestDoublyList_DelBeforeHeadElement(t *testing.T) {
	list := structures.NewDoublyList()
	list.PushTail("A")
	list.PushTail("B")

	ok := list.DelBefore("A")
	assert.False(t, ok) // перед головой ничего нет
	assert.Equal(t, 2, list.GetSize())
}

// --- DelAfter: обычный случай ---
func TestDoublyList_DelAfterMiddle(t *testing.T) {
	list := structures.NewDoublyList()
	list.PushTail("A")
	list.PushTail("B")
	list.PushTail("C")
	list.PushTail("D")

	ok := list.DelAfter("B") // удаляет "C"
	assert.True(t, ok)
	assert.Equal(t, 3, list.GetSize())
	assert.Equal(t, "A", list.GetIndex(0))
	assert.Equal(t, "B", list.GetIndex(1))
	assert.Equal(t, "D", list.GetIndex(2))
}

// --- DelAfter: удаление хвоста (toDelete.Next == nil) ---
func TestDoublyList_DelAfterTail(t *testing.T) {
	list := structures.NewDoublyList()
	list.PushTail("A")
	list.PushTail("B")
	list.PushTail("C")

	ok := list.DelAfter("B") // удаляет "C" (хвост)
	assert.True(t, ok)
	assert.Equal(t, 2, list.GetSize())
	assert.Equal(t, "B", list.GetTail())
}

// --- DelAfter: элемент не найден (cur == nil) ---
func TestDoublyList_DelAfterNotFound(t *testing.T) {
	list := structures.NewDoublyList()
	list.PushTail("A")

	ok := list.DelAfter("Z")
	assert.False(t, ok)
	assert.Equal(t, 1, list.GetSize())
}

// --- DelAfter: элемент — хвост (cur.Next == nil) ---
func TestDoublyList_DelAfterTailElement(t *testing.T) {
	list := structures.NewDoublyList()
	list.PushTail("A")
	list.PushTail("B")

	ok := list.DelAfter("B")
	assert.False(t, ok) // после хвоста ничего нет
	assert.Equal(t, 2, list.GetSize())
}

// --- DelValue: удаление головы (cur.Prev == nil) ---
func TestDoublyList_DelValueHead(t *testing.T) {
	list := structures.NewDoublyList()
	list.PushTail("A")
	list.PushTail("B")
	list.PushTail("C")

	ok := list.DelValue("A")
	assert.True(t, ok)
	assert.Equal(t, 2, list.GetSize())
	assert.Equal(t, "B", list.GetHead())
}

// --- DelValue: удаление хвоста (cur.Next == nil) ---
func TestDoublyList_DelValueTail(t *testing.T) {
	list := structures.NewDoublyList()
	list.PushTail("A")
	list.PushTail("B")
	list.PushTail("C")

	ok := list.DelValue("C")
	assert.True(t, ok)
	assert.Equal(t, 2, list.GetSize())
	assert.Equal(t, "B", list.GetTail())
}

// --- DelValue: удаление середины ---
func TestDoublyList_DelValueMiddle(t *testing.T) {
	list := structures.NewDoublyList()
	list.PushTail("A")
	list.PushTail("B")
	list.PushTail("C")

	ok := list.DelValue("B")
	assert.True(t, ok)
	assert.Equal(t, 2, list.GetSize())
	assert.Equal(t, "A", list.GetIndex(0))
	assert.Equal(t, "C", list.GetIndex(1))
}

// --- DelValue: элемент не найден (cur == nil) ---
func TestDoublyList_DelValueNotFound(t *testing.T) {
	list := structures.NewDoublyList()
	list.PushTail("A")

	ok := list.DelValue("Z")
	assert.False(t, ok)
	assert.Equal(t, 1, list.GetSize())
}

// --- DelValue: удаление единственного элемента ---
func TestDoublyList_DelValueSingle(t *testing.T) {
	list := structures.NewDoublyList()
	list.PushTail("A")

	ok := list.DelValue("A")
	assert.True(t, ok)
	assert.Equal(t, 0, list.GetSize())
	assert.Equal(t, "EMPTY", list.GetHead())
	assert.Equal(t, "EMPTY", list.GetTail())
}
// --- PushBefore: элемент не найден ---
func TestDoublyList_PushBeforeNotFound(t *testing.T) {
	list := structures.NewDoublyList()
	list.PushTail("A")
	list.PushTail("B")

	ok := list.PushBefore("Z", "X")
	assert.False(t, ok)
	assert.Equal(t, 2, list.GetSize())
}

// --- PushBefore: вставка перед головой (cur.Prev == nil → l.head = node) ---
func TestDoublyList_PushBeforeHead(t *testing.T) {
	list := structures.NewDoublyList()
	list.PushTail("A")
	list.PushTail("B")

	ok := list.PushBefore("A", "X")
	assert.True(t, ok)
	assert.Equal(t, 3, list.GetSize())
	assert.Equal(t, "X", list.GetHead())
	assert.Equal(t, "B", list.GetTail())
}

// --- PushBefore: вставка в середину (cur.Prev != nil) ---
func TestDoublyList_PushBeforeMiddle(t *testing.T) {
	list := structures.NewDoublyList()
	list.PushTail("A")
	list.PushTail("B")
	list.PushTail("C")

	ok := list.PushBefore("C", "X")
	assert.True(t, ok)
	assert.Equal(t, 4, list.GetSize())
	assert.Equal(t, "X", list.GetIndex(2))
}

// --- PushHead: вставка в пустой список (l.tail == nil → l.tail = node) ---
func TestDoublyList_PushHeadEmpty(t *testing.T) {
	list := structures.NewDoublyList()
	list.PushHead("A")

	assert.Equal(t, 1, list.GetSize())
	assert.Equal(t, "A", list.GetHead())
	assert.Equal(t, "A", list.GetTail())
}

// --- PushHead: вставка в непустой список (l.head != nil → l.head.Prev = node) ---
func TestDoublyList_PushHeadNonEmpty(t *testing.T) {
	list := structures.NewDoublyList()
	list.PushTail("A")
	list.PushTail("B")

	list.PushHead("X")
	assert.Equal(t, 3, list.GetSize())
	assert.Equal(t, "X", list.GetHead())
	assert.Equal(t, "B", list.GetTail())
}