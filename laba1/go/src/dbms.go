package src

import (
	"bufio"
	"fmt"
	"os"
	"strings"
)

type DBMS struct {
	Filename string
	Arrays   map[string]*Array
	FLists   map[string]*SinglyList
	LLists   map[string]*DoublyList
	Stacks   map[string]*Stack
	Queues   map[string]*Queue
}

func NewDBMS(filename string) *DBMS {
	return &DBMS{
		Filename: filename, 
		Arrays:   make(map[string]*Array), 
		FLists:   make(map[string]*SinglyList),
		LLists:   make(map[string]*DoublyList), 
		Stacks:   make(map[string]*Stack),
		Queues:   make(map[string]*Queue),
	}
}

func (d *DBMS) Load() {
	file, err := os.Open(d.Filename)
	if err != nil { return }
	defer file.Close()
	
	scanner := bufio.NewScanner(file)
	for scanner.Scan() {
		fields := strings.Fields(scanner.Text())
		if len(fields) < 3 { continue }
		typ, name := fields[0], fields[1]
		
		if typ == "M" { 
			arr := &Array{}
			arr.Items = append(arr.Items, fields[3:]...)
			d.Arrays[name] = arr
		} else if typ == "F" { 
			lst := &SinglyList{}
			for _, v := range fields[3:] { lst.Push(v, "tail", "") }
			d.FLists[name] = lst
		} else if typ == "L" { 
			lst := &DoublyList{}
			for _, v := range fields[3:] { lst.Push(v, "tail", "") }
			d.LLists[name] = lst
		} else if typ == "S" { 
			st := &Stack{}
			st.Load(fields[3:])
			d.Stacks[name] = st
		} else if typ == "Q" { 
			q := &Queue{}
			q.Load(fields[3:])
			d.Queues[name] = q
		}
	}
}

func (d *DBMS) Save() {
	file, _ := os.Create(d.Filename)
	defer file.Close()
	
	for name, a := range d.Arrays { fmt.Fprintf(file, "M %s %s\n", name, a.Save()) }
	for name, l := range d.FLists { fmt.Fprintf(file, "F %s %s\n", name, l.Save()) }
	for name, l := range d.LLists { fmt.Fprintf(file, "L %s %s\n", name, l.Save()) }
	for name, s := range d.Stacks { fmt.Fprintf(file, "S %s %s\n", name, s.Save()) }
	for name, q := range d.Queues { fmt.Fprintf(file, "Q %s %s\n", name, q.Save()) }
}

func (d *DBMS) PrintAny(name string) {
	// ИСПРАВЛЕНИЕ СИНТАКСИСА ЗДЕСЬ (else на той же строке)
	if a, ok := d.Arrays[name]; ok {
		fmt.Println(strings.Join(a.Items, " "))
	} else if l, ok := d.FLists[name]; ok {
		l.Print()
	} else if l, ok := d.LLists[name]; ok {
		l.Print(false)
	} else if s, ok := d.Stacks[name]; ok {
		fmt.Println(s.Save())
	} else if q, ok := d.Queues[name]; ok {
		fmt.Println(q.Save())
	} else {
		fmt.Println("NOT_FOUND")
	}
}

func (d *DBMS) Execute(line string) {
	fields := strings.Fields(line)
	if len(fields) == 0 { return }
	
	cmd := fields[0]
	if cmd == "SAVE" { d.Save(); fmt.Println("OK"); return }
	if cmd == "LOAD" { d.Load(); fmt.Println("OK"); return }
	if cmd == "PRINT" && len(fields) >= 2 { d.PrintAny(fields[1]); return }
	
	if len(fields) < 2 { return }
	name := fields[1]
	op := cmd[1:]
	
	switch cmd[0] {
	case 'M':
		if op == "PUSH" { 
			if d.Arrays[name] == nil { d.Arrays[name] = &Array{} }
			d.Arrays[name].Push(fields[2]) 
		}
	case 'F':
		if d.FLists[name] == nil { d.FLists[name] = &SinglyList{} }
		if op == "PUSH" { 
			mode := fields[3]
			ref := ""
			if len(fields) >= 5 { ref = fields[4] }
			d.FLists[name].Push(fields[2], mode, ref) 
		} else if op == "DEL" { 
			mode := fields[2]
			ref := ""
			if len(fields) >= 4 { ref = fields[3] }
			d.FLists[name].Del(mode, ref) 
		}
	case 'L':
		if d.LLists[name] == nil { d.LLists[name] = &DoublyList{} }
		if op == "PUSH" { 
			mode := fields[3]
			ref := ""
			if len(fields) >= 5 { ref = fields[4] }
			d.LLists[name].Push(fields[2], mode, ref) 
		} else if op == "DEL" { 
			mode := fields[2]
			ref := ""
			if len(fields) >= 4 { ref = fields[3] }
			d.LLists[name].Del(mode, ref) 
		}
	case 'S':
		if d.Stacks[name] == nil { d.Stacks[name] = &Stack{} }
		if op == "PUSH" { 
			d.Stacks[name].Push(fields[2]) 
		} else if op == "POP" { 
			fmt.Println(d.Stacks[name].Pop()) 
		}
	case 'Q':
		if d.Queues[name] == nil { d.Queues[name] = &Queue{} }
		if op == "PUSH" { 
			d.Queues[name].Push(fields[2]) 
		} else if op == "POP" { 
			fmt.Println(d.Queues[name].Pop()) 
		}
	}
}