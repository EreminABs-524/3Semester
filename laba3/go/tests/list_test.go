package structures_test

import (
	"os"
	"testing"

	"github.com/stretchr/testify/assert"
	"lab3/structures"
)

// --- Тесты для PushAfter (покрывают красные строки в PushAfter) ---
func TestSinglyList_PushAfterHead(t *testing.T) {
	list := structures.NewSinglyList()
	list.PushTail("A")
	list.PushTail("B")
	// Вставляем после головы "A"
	ok := list.PushAfter("A", "X")
	assert.True(t, ok)
	assert.Equal(t, 3, list.Size)
	assert.Equal(t, "X", list.GetIndex(1))
}

func TestSinglyList_PushAfterTail(t *testing.T) {
	list := structures.NewSinglyList()
	list.PushTail("A")
	list.PushTail("B")
	// Вставляем после хвоста "B" — должен сдвинуться tail
	ok := list.PushAfter("B", "Y")
	assert.True(t, ok)
	assert.Equal(t, "Y", list.GetTail())
	assert.Equal(t, 3, list.Size)
}

func TestSinglyList_PushAfterNotFound(t *testing.T) {
	list := structures.NewSinglyList()
	list.PushTail("A")
	// Пытаемся вставить после несуществующего "Z"
	ok := list.PushAfter("Z", "X")
	assert.False(t, ok)
	assert.Equal(t, 1, list.Size)
}

func TestSinglyList_PushAfterEmpty(t *testing.T) {
	list := structures.NewSinglyList()
	ok := list.PushAfter("A", "X")
	assert.False(t, ok)
}

// --- Тесты для DelHead (покрывают весь метод DelHead) ---
func TestSinglyList_DelHead(t *testing.T) {
	list := structures.NewSinglyList()
	list.PushTail("A")
	list.PushTail("B")
	list.PushTail("C")

	ok := list.DelHead()
	assert.True(t, ok)
	assert.Equal(t, 2, list.Size)
	assert.Equal(t, "B", list.GetHead())
}

func TestSinglyList_DelHeadSingle(t *testing.T) {
	list := structures.NewSinglyList()
	list.PushTail("A")
	ok := list.DelHead()
	assert.True(t, ok)
	assert.Equal(t, 0, list.Size)
	assert.Equal(t, "EMPTY", list.GetHead())
	assert.Equal(t, "EMPTY", list.GetTail())
}

func TestSinglyList_DelHeadEmpty(t *testing.T) {
	list := structures.NewSinglyList()
	ok := list.DelHead()
	assert.False(t, ok)
}

// --- Тесты для DelTail (покрывают весь метод DelTail) ---
func TestSinglyList_DelTail(t *testing.T) {
	list := structures.NewSinglyList()
	list.PushTail("A")
	list.PushTail("B")
	list.PushTail("C")

	ok := list.DelTail()
	assert.True(t, ok)
	assert.Equal(t, 2, list.Size)
	assert.Equal(t, "B", list.GetTail())
}

func TestSinglyList_DelTailSingle(t *testing.T) {
	list := structures.NewSinglyList()
	list.PushTail("A")
	ok := list.DelTail()
	assert.True(t, ok)
	assert.Equal(t, 0, list.Size)
}

func TestSinglyList_DelTailEmpty(t *testing.T) {
	list := structures.NewSinglyList()
	ok := list.DelTail()
	assert.False(t, ok)
}

// --- Тесты для DelValue (покрывают весь метод DelValue) ---
func TestSinglyList_DelValueHead(t *testing.T) {
	list := structures.NewSinglyList()
	list.PushTail("A")
	list.PushTail("B")
	list.PushTail("C")

	ok := list.DelValue("A") // удаляем голову
	assert.True(t, ok)
	assert.Equal(t, "B", list.GetHead())
	assert.Equal(t, 2, list.Size)
}

func TestSinglyList_DelValueMiddle(t *testing.T) {
	list := structures.NewSinglyList()
	list.PushTail("A")
	list.PushTail("B")
	list.PushTail("C")

	ok := list.DelValue("B") // удаляем середину
	assert.True(t, ok)
	assert.Equal(t, "A", list.GetIndex(0))
	assert.Equal(t, "C", list.GetIndex(1))
	assert.Equal(t, 2, list.Size)
}

func TestSinglyList_DelValueTail(t *testing.T) {
	list := structures.NewSinglyList()
	list.PushTail("A")
	list.PushTail("B")
	list.PushTail("C")

	ok := list.DelValue("C") // удаляем хвост
	assert.True(t, ok)
	assert.Equal(t, "B", list.GetTail())
	assert.Equal(t, 2, list.Size)
}

func TestSinglyList_DelValueNotFound(t *testing.T) {
	list := structures.NewSinglyList()
	list.PushTail("A")
	list.PushTail("B")

	ok := list.DelValue("Z")
	assert.False(t, ok)
	assert.Equal(t, 2, list.Size)
}

func TestSinglyList_DelValueEmpty(t *testing.T) {
	list := structures.NewSinglyList()
	ok := list.DelValue("A")
	assert.False(t, ok)
}

// --- Тесты для сериализации SinglyList (текст и бинарь) ---
func TestSinglyList_SerializeTextRoundTrip(t *testing.T) {
	list1 := structures.NewSinglyList()
	list1.PushTail("X")
	list1.PushTail("Y")
	list1.PushTail("Z")

	err := list1.SerializeText("test_slist.txt")
	assert.NoError(t, err)

	list2 := structures.NewSinglyList()
	err = list2.DeserializeText("test_slist.txt")
	assert.NoError(t, err)
	assert.Equal(t, 3, list2.Size)
	assert.Equal(t, "X", list2.GetHead())
	assert.Equal(t, "Z", list2.GetTail())
	assert.Equal(t, "Y", list2.GetIndex(1))

	os.Remove("test_slist.txt")
}

func TestSinglyList_SerializeBinaryRoundTrip(t *testing.T) {
	list1 := structures.NewSinglyList()
	list1.PushTail("bin1")
	list1.PushTail("bin2")

	err := list1.SerializeBinary("test_slist.bin")
	assert.NoError(t, err)

	list2 := structures.NewSinglyList()
	err = list2.DeserializeBinary("test_slist.bin")
	assert.NoError(t, err)
	assert.Equal(t, 2, list2.Size)
	assert.Equal(t, "bin1", list2.GetHead())
	assert.Equal(t, "bin2", list2.GetTail())

	os.Remove("test_slist.bin")
}

func TestSinglyList_SerializeEmpty(t *testing.T) {
	list := structures.NewSinglyList()
	err := list.SerializeText("test_empty.txt")
	assert.NoError(t, err)

	list2 := structures.NewSinglyList()
	err = list2.DeserializeText("test_empty.txt")
	assert.NoError(t, err)
	assert.Equal(t, 0, list2.Size)

	os.Remove("test_empty.txt")
}
// --- SinglyList: PushAfter ---
func TestSinglyList_PushAfter(t *testing.T) {
	list := structures.NewSinglyList()
	list.PushTail("A")
	list.PushTail("B")
	list.PushTail("C")

	ok := list.PushAfter("B", "X")
	assert.True(t, ok)
	assert.Equal(t, "X", list.GetIndex(2))

	ok = list.PushAfter("C", "Y")
	assert.True(t, ok)
	assert.Equal(t, "Y", list.GetTail())

	ok = list.PushAfter("Z", "W")
	assert.False(t, ok)
}

// --- SinglyList: DelValue ---
func TestSinglyList_DelValue(t *testing.T) {
	list := structures.NewSinglyList()
	list.PushTail("A")
	list.PushTail("B")
	list.PushTail("C")

	ok := list.DelValue("B")
	assert.True(t, ok)
	assert.Equal(t, -1, list.Search("B"))

	ok = list.DelValue("A")
	assert.True(t, ok)
	assert.Equal(t, "C", list.GetHead())

	ok = list.DelValue("Z")
	assert.False(t, ok)
}
// --- DelBefore: пустой список ---
func TestSinglyList_DelBeforeEmpty(t *testing.T) {
	list := structures.NewSinglyList()
	ok := list.DelBefore("A")
	assert.False(t, ok)
}

// --- DelBefore: ref — это голова (нельзя удалить перед головой) ---
func TestSinglyList_DelBeforeHeadRef(t *testing.T) {
	list := structures.NewSinglyList()
	list.PushTail("A")
	list.PushTail("B")

	ok := list.DelBefore("A")
	assert.False(t, ok)
	assert.Equal(t, 2, list.Size)
}

// --- DelBefore: в списке только один элемент (Head.Next == nil) ---
func TestSinglyList_DelBeforeSingleElement(t *testing.T) {
	list := structures.NewSinglyList()
	list.PushTail("A")

	ok := list.DelBefore("A")
	assert.False(t, ok)
	assert.Equal(t, 1, list.Size)
}

// --- DelBefore: ref — второй элемент (удаляется голова через DelHead) ---
func TestSinglyList_DelBeforeSecondElement(t *testing.T) {
	list := structures.NewSinglyList()
	list.PushTail("A")
	list.PushTail("B")
	list.PushTail("C")

	ok := list.DelBefore("B") // удалит "A" (голову)
	assert.True(t, ok)
	assert.Equal(t, 2, list.Size)
	assert.Equal(t, "B", list.GetHead())
}

// --- DelBefore: обычный случай (удаление в середине) ---
func TestSinglyList_DelBeforeMiddle(t *testing.T) {
	list := structures.NewSinglyList()
	list.PushTail("A")
	list.PushTail("B")
	list.PushTail("C")
	list.PushTail("D")

	ok := list.DelBefore("D") // удалит "C"
	assert.True(t, ok)
	assert.Equal(t, 3, list.Size)
	assert.Equal(t, "B", list.GetIndex(1))
}

// --- DelBefore: элемент не найден ---
func TestSinglyList_DelBeforeNotFound(t *testing.T) {
	list := structures.NewSinglyList()
	list.PushTail("A")
	list.PushTail("B")

	ok := list.DelBefore("Z")
	assert.False(t, ok)
	assert.Equal(t, 2, list.Size)
}

// --- DelAfter: элемент не найден ---
func TestSinglyList_DelAfterNotFound(t *testing.T) {
	list := structures.NewSinglyList()
	list.PushTail("A")
	list.PushTail("B")

	ok := list.DelAfter("Z")
	assert.False(t, ok)
	assert.Equal(t, 2, list.Size)
}

// --- DelAfter: после элемента ничего нет (он — хвост) ---
func TestSinglyList_DelAfterTailRef(t *testing.T) {
	list := structures.NewSinglyList()
	list.PushTail("A")
	list.PushTail("B")

	ok := list.DelAfter("B")
	assert.False(t, ok)
	assert.Equal(t, 2, list.Size)
}

// --- DelAfter: удаление хвоста (cur.Next == l.Tail) ---
func TestSinglyList_DelAfterTail(t *testing.T) {
	list := structures.NewSinglyList()
	list.PushTail("A")
	list.PushTail("B")
	list.PushTail("C")

	ok := list.DelAfter("B") // удалит "C" (хвост)
	assert.True(t, ok)
	assert.Equal(t, 2, list.Size)
	assert.Equal(t, "B", list.GetTail())
}

// --- DelAfter: обычное удаление в середине ---
func TestSinglyList_DelAfterMiddle(t *testing.T) {
	list := structures.NewSinglyList()
	list.PushTail("A")
	list.PushTail("B")
	list.PushTail("C")
	list.PushTail("D")

	ok := list.DelAfter("B") // удалит "C"
	assert.True(t, ok)
	assert.Equal(t, 3, list.Size)
	assert.Equal(t, "D", list.GetIndex(2))
}

// --- PushBefore: пустой список ---
func TestSinglyList_PushBeforeEmpty(t *testing.T) {
	list := structures.NewSinglyList()
	ok := list.PushBefore("A", "X")
	assert.False(t, ok)
}

// --- PushBefore: вставка перед головой ---
func TestSinglyList_PushBeforeHead(t *testing.T) {
	list := structures.NewSinglyList()
	list.PushTail("A")
	list.PushTail("B")

	ok := list.PushBefore("A", "X")
	assert.True(t, ok)
	assert.Equal(t, 3, list.Size)
	assert.Equal(t, "X", list.GetHead())
}

// --- PushBefore: вставка в середину ---
func TestSinglyList_PushBeforeMiddle(t *testing.T) {
	list := structures.NewSinglyList()
	list.PushTail("A")
	list.PushTail("B")
	list.PushTail("C")

	ok := list.PushBefore("C", "X")
	assert.True(t, ok)
	assert.Equal(t, 4, list.Size)
	assert.Equal(t, "X", list.GetIndex(2))
}

// --- PushBefore: элемент не найден ---
func TestSinglyList_PushBeforeNotFound(t *testing.T) {
	list := structures.NewSinglyList()
	list.PushTail("A")

	ok := list.PushBefore("Z", "X")
	assert.False(t, ok)
	assert.Equal(t, 1, list.Size)
}

// --- PushHead: вставка в пустой список (l.Tail == nil) ---
func TestSinglyList_PushHeadEmpty(t *testing.T) {
	list := structures.NewSinglyList()
	list.PushHead("A")

	assert.Equal(t, 1, list.Size)
	assert.Equal(t, "A", list.GetHead())
	assert.Equal(t, "A", list.GetTail())
}

// --- PushHead: вставка в непустой список ---
func TestSinglyList_PushHeadNonEmpty(t *testing.T) {
	list := structures.NewSinglyList()
	list.PushTail("A")
	list.PushTail("B")

	list.PushHead("X")
	assert.Equal(t, 3, list.Size)
	assert.Equal(t, "X", list.GetHead())
	assert.Equal(t, "B", list.GetTail())
}