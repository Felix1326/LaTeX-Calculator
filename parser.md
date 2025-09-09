To achieve LaTeX conversion to code, we would like a kind of parser to transform everything into simple code.
To do this, we will transform the latex code to a tree, in which the bottom levels will be executed first, then the next layer, and so on. 
Then, we will transform every layer into tokens. These tokens will be divised into a couple categories.
1) Operations: the mathematical operations, which follow the order of operation rules
2) Values: these can be any kind of primitive or class value, as long as the operations work. There are two ways to pass values: directly via any input, or via another formula. This is why it is important to declare all formulas in order.
3) Non-Math mode: every formula not inside mathmode will get ignored by the compiler
4) Special characters, which don't fall under the previous categories


There is a bunch of characters we don't want to include in a mathematical operation.
The following is a list of things to look out for when writing the latex parser.
1) subscript, which needs to generally be ignored
2) superscript, which when used as an exponent needs to actually be interpreted
3) greek letters, because of their common use as variables, will need to be returned as such. Also, delta's followed by a letter may be both a single variable or two variables, but we will interpret it as one
