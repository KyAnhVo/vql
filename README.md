VQL: A vector DB buit to use alongside sqlite
=============================================

Idea
----

This is a vector DB project that aims to work alongside an existing
sqlite file.

For any currently existing sqlite file, you can add this program in to
use alongside and add no changes to the default sqlite file and operations
that are currently "with" it.

How it works?
-------------

### Defining the metric space

You can define the metric space by first define the vector, and then
define how the metric space can be calculated.

The following example is of a vql file that, from the joined table
users and machines, construct a metric space of the vectors in the
form `[users.friend_count, machines.login_counts]`

```vql
# File: my-metric-space.vql

# Aliasing can be used to alias a table or a column of a table.
alias u := users;
alias m := machines;

# This defines the vector space v1 that uses sql-like syntax
Vector v1 :=  (u.friend_count, m.login_counts) FROM u JOIN m WHERE 
              u.user_id = m.user_d;

# This means that the metric function m1 on space map(v1) uses the provided
# mapping function and L2 distance.
Metric m1:v1 := L2, x => {
  (log(x.u.friend_count + 1), x.m.login_counts / 10)
};
```

Compiling this file via

```
vql compile my-metric-space.vql original-sqlite-file.db
```

Will create a `my-metric-space.vql.indexes`.

### Using the defined metric space

Suppose our v1 vector is of type `(int, int)`. Then we have a file
of vectors, name is `my-vectors.vql.query`:

```
v11: m1, (3, 3), k=3
v12: m1, (4, 6), k=2
```

Running it via

```
vql search my-metric-space.vql.indexes my-vectors.vql.query
```

will result in the following file, default name if not use `-name` is 
`my-query-result.vql.query.result`:

```
v11:
(1, 1)
(1, 2)
(1, 3)

v22:
(4, 5)
(4, 4)
```

The specific grammar will be stated below.

Grammar
-------

### .vql

```
Program = AliasBlock { MetricSpace | VectorSpace } .

AliasBlock = { AliasStatement } .
AliasStatement = "alias" Identifier ":=" Identifier [ "." Identifier ] .

VectorSpace = "Vector" Identifier ":=" VectorSpaceDef ";" .
VectorSpaceDef = TO BE DECIDED .

MetricSpace = "Metric" Identifier ":" Identifier ":="
              DistanceFunction ","
              Identifier "=>" "{" MetricSpaceDef "}" ";" .
MetricSpaceDef = TO BE DECIDED .
DistanceFunction = "L1" | "L2" | "cosine" | TO BE ADDED .
```

### .vql.query

```
Program = { SearchStatement "\n" } .
SearchStatement = Identifier ":" 
                  Identifier ","
                  "(" Value { "," Value } [ "," ] ")" ","
                  "k=" Integer [ "," ] .
```

### .vql.query.result

```
Program = { SearchResult "\n" } .
SearchResult =  Identifier ":" "\n"
                { "(" Value { "," Value } [ "," ] ")" "," } "\n"
```
