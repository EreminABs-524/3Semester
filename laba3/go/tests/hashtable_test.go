package structures_test

import (
	"os"
	"testing"

	"github.com/stretchr/testify/assert"
	"lab3/structures"
)

// --- HashTableChaining SerializeText / DeserializeText ---
func TestHashTableChaining_SerializeText(t *testing.T) {
	ht1 := structures.NewHashTableChaining()
	ht1.Insert("apple", "red")
	ht1.Insert("banana", "yellow")
	ht1.Insert("cherry", "dark_red")

	err := ht1.SerializeText("test_ht.txt")
	assert.NoError(t, err)

	ht2 := structures.NewHashTableChaining()
	err = ht2.DeserializeText("test_ht.txt")
	assert.NoError(t, err)
	assert.Equal(t, "red", ht2.Get("apple"))
	assert.Equal(t, "yellow", ht2.Get("banana"))
	assert.Equal(t, "dark_red", ht2.Get("cherry"))
	assert.Equal(t, "NOT_FOUND", ht2.Get("grape"))

	os.Remove("test_ht.txt")
}

// --- HashTableChaining SerializeBinary / DeserializeBinary (КРАСНЫЕ СТРОКИ) ---
func TestHashTableChaining_SerializeBinary(t *testing.T) {
	ht1 := structures.NewHashTableChaining()
	ht1.Insert("key1", "val1")
	ht1.Insert("key2", "val2")
	ht1.Insert("key3", "val3")

	err := ht1.SerializeBinary("test_ht.bin")
	assert.NoError(t, err)

	ht2 := structures.NewHashTableChaining()
	err = ht2.DeserializeBinary("test_ht.bin")
	assert.NoError(t, err)
	assert.Equal(t, "val1", ht2.Get("key1"))
	assert.Equal(t, "val2", ht2.Get("key2"))
	assert.Equal(t, "val3", ht2.Get("key3"))
	assert.Equal(t, "NOT_FOUND", ht2.Get("key4"))

	os.Remove("test_ht.bin")
}

// --- HashTableChaining пустая ---
func TestHashTableChaining_SerializeEmpty(t *testing.T) {
	ht1 := structures.NewHashTableChaining()
	err := ht1.SerializeBinary("test_ht_empty.bin")
	assert.NoError(t, err)

	ht2 := structures.NewHashTableChaining()
	err = ht2.DeserializeBinary("test_ht_empty.bin")
	assert.NoError(t, err)
	assert.Equal(t, "NOT_FOUND", ht2.Get("any"))

	os.Remove("test_ht_empty.bin")
}

// --- HashTableChaining с коллизиями (больше элементов) ---
func TestHashTableChaining_SerializeBinaryMany(t *testing.T) {
	ht1 := structures.NewHashTableChaining()
	for i := 0; i < 50; i++ {
		ht1.Insert("k"+string(rune('A'+i%26))+string(rune('0'+i/26)), "v"+string(rune('0'+i)))
	}

	err := ht1.SerializeBinary("test_ht_many.bin")
	assert.NoError(t, err)

	ht2 := structures.NewHashTableChaining()
	err = ht2.DeserializeBinary("test_ht_many.bin")
	assert.NoError(t, err)
	assert.Equal(t, 50, ht2.Size)

	os.Remove("test_ht_many.bin")
}

// --- HashTableChaining с обновлением значения ---
func TestHashTableChaining_SerializeBinaryUpdate(t *testing.T) {
	ht1 := structures.NewHashTableChaining()
	ht1.Insert("key", "old")
	ht1.Insert("key", "new") // обновление

	err := ht1.SerializeBinary("test_ht_upd.bin")
	assert.NoError(t, err)

	ht2 := structures.NewHashTableChaining()
	err = ht2.DeserializeBinary("test_ht_upd.bin")
	assert.NoError(t, err)
	assert.Equal(t, "new", ht2.Get("key"))

	os.Remove("test_ht_upd.bin")
}

// --- HashTableChaining: SerializeBinary Empty ---
func TestHashTableChaining_SerializeBinaryEmpty(t *testing.T) {
	ht := structures.NewHashTableChaining()
	err := ht.SerializeBinary("test_ht_empty.bin")
	assert.NoError(t, err)

	ht2 := structures.NewHashTableChaining()
	err = ht2.DeserializeBinary("test_ht_empty.bin")
	assert.NoError(t, err)
	assert.Equal(t, "NOT_FOUND", ht2.Get("any"))

	os.Remove("test_ht_empty.bin")
}
// --- Remove: удаление из середины цепочки (prev != nil) ---
func TestHashTableChaining_RemoveMiddle(t *testing.T) {
	ht := structures.NewHashTableChaining()
	// Вставляем несколько элементов, которые с высокой вероятностью попадут в одну корзину
	ht.Insert("key1", "val1")
	ht.Insert("key2", "val2")
	ht.Insert("key3", "val3")

	// Удаляем элемент из середины (не голову цепочки)
	ok := ht.Remove("key2")
	assert.True(t, ok)
	assert.Equal(t, "NOT_FOUND", ht.Get("key2"))
	assert.Equal(t, "val1", ht.Get("key1"))
	assert.Equal(t, "val3", ht.Get("key3"))
}

// --- Remove: удаление головы цепочки (prev == nil → h.Table[idx] = cur.Next) ---
func TestHashTableChaining_RemoveHead(t *testing.T) {
	ht := structures.NewHashTableChaining()
	ht.Insert("key1", "val1")
	ht.Insert("key2", "val2")

	// Удаляем элемент, который является головой цепочки
	ok := ht.Remove("key1")
	assert.True(t, ok)
	assert.Equal(t, "NOT_FOUND", ht.Get("key1"))
}

// --- Remove: элемент не найден ---
func TestHashTableChaining_RemoveNotFound(t *testing.T) {
	ht := structures.NewHashTableChaining()
	ht.Insert("key1", "val1")

	ok := ht.Remove("nonexistent")
	assert.False(t, ok)
	assert.Equal(t, 1, ht.Size)
}

// --- Remove: удаление единственного элемента в корзине ---
func TestHashTableChaining_RemoveSingle(t *testing.T) {
	ht := structures.NewHashTableChaining()
	ht.Insert("key1", "val1")

	ok := ht.Remove("key1")
	assert.True(t, ok)
	assert.Equal(t, 0, ht.Size)
	assert.Equal(t, "NOT_FOUND", ht.Get("key1"))
}