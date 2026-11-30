package src

import "strconv"

type Array struct {
	Items []string
}

func (a *Array) Push(val string) {
	a.Items = append(a.Items, val)
}

func (a *Array) Len() int {
	return len(a.Items)
}

func (a *Array) Get(idx int) string {
	if idx >= 0 && idx < len(a.Items) {
		return a.Items[idx]
	}
	return ""
}

func (a *Array) Save() string {
	res := strconv.Itoa(len(a.Items))
	for _, v := range a.Items {
		res += " " + v
	}
	return res
}