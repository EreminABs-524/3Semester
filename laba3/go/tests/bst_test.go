package structures_test

import (
	"os"
	"testing"
	"github.com/stretchr/testify/assert"
	"lab3/structures"
)

func TestBST_InsertAndSearch(t *testing.T) {
	tree := structures.NewBST()
	assert.Equal(t, 1, tree.Insert(10))
	assert.Equal(t, 2, tree.Insert(5))
	assert.Equal(t, 2, tree.Insert(15))
	assert.True(t, tree.Search(5))
	assert.True(t, tree.Search(15))
	assert.False(t, tree.Search(20))
}

func TestBST_Duplicate(t *testing.T) {
	tree := structures.NewBST()
	tree.Insert(10)
	assert.Equal(t, -1, tree.Insert(10))
}

func TestBST_IsFull(t *testing.T) {
	tree := structures.NewBST()
	tree.Insert(10)
	tree.Insert(5)
	tree.Insert(15)
	assert.True(t, tree.IsFull())
	tree.Insert(3)
	assert.False(t, tree.IsFull())
}

func TestBST_Serialization(t *testing.T) {
	tree1 := structures.NewBST()
	tree1.Insert(10)
	tree1.Insert(5)
	tree1.Insert(15)
	tree1.SerializeText("test_bst.txt")

	tree2 := structures.NewBST()
	tree2.DeserializeText("test_bst.txt")
	assert.True(t, tree2.Search(10))
	assert.True(t, tree2.Search(5))
	assert.True(t, tree2.Search(15))
	os.Remove("test_bst.txt")
}

func BenchmarkBST_Insert(b *testing.B) {
	tree := structures.NewBST()
	for i := 0; i < b.N; i++ {
		tree.Insert(i)
	}
}
// --- SerializeBinary / DeserializeBinary: обычное дерево ---
func TestBST_SerializeBinary(t *testing.T) {
	tree1 := structures.NewBST()
	tree1.Insert(10)
	tree1.Insert(5)
	tree1.Insert(15)
	tree1.Insert(3)
	tree1.Insert(7)

	err := tree1.SerializeBinary("test_bst.bin")
	assert.NoError(t, err)

	tree2 := structures.NewBST()
	err = tree2.DeserializeBinary("test_bst.bin")
	assert.NoError(t, err)

	assert.True(t, tree2.Search(10))
	assert.True(t, tree2.Search(5))
	assert.True(t, tree2.Search(15))
	assert.True(t, tree2.Search(3))
	assert.True(t, tree2.Search(7))
	assert.False(t, tree2.Search(99))

	os.Remove("test_bst.bin")
}

// --- SerializeBinary / DeserializeBinary: пустое дерево ---
func TestBST_SerializeBinaryEmpty(t *testing.T) {
	tree1 := structures.NewBST()

	err := tree1.SerializeBinary("test_bst_empty.bin")
	assert.NoError(t, err)

	tree2 := structures.NewBST()
	err = tree2.DeserializeBinary("test_bst_empty.bin")
	assert.NoError(t, err)
	assert.False(t, tree2.Search(10))

	os.Remove("test_bst_empty.bin")
}

// --- SerializeBinary / DeserializeBinary: дерево с одним узлом ---
func TestBST_SerializeBinarySingle(t *testing.T) {
	tree1 := structures.NewBST()
	tree1.Insert(42)

	err := tree1.SerializeBinary("test_bst_single.bin")
	assert.NoError(t, err)

	tree2 := structures.NewBST()
	err = tree2.DeserializeBinary("test_bst_single.bin")
	assert.NoError(t, err)
	assert.True(t, tree2.Search(42))
	assert.False(t, tree2.Search(10))

	os.Remove("test_bst_single.bin")
}

// --- SerializeBinary / DeserializeBinary: большое дерево ---
func TestBST_SerializeBinaryLarge(t *testing.T) {
	tree1 := structures.NewBST()
	for i := 0; i < 50; i++ {
		tree1.Insert(i * 2)
	}

	err := tree1.SerializeBinary("test_bst_large.bin")
	assert.NoError(t, err)

	tree2 := structures.NewBST()
	err = tree2.DeserializeBinary("test_bst_large.bin")
	assert.NoError(t, err)

	for i := 0; i < 50; i++ {
		assert.True(t, tree2.Search(i*2))
	}
	assert.False(t, tree2.Search(999))

	os.Remove("test_bst_large.bin")
}