# rules on how to create testcases

- prefer separate TEST cases per behavior instead of combining multiple behaviors in one test
- unless a testcase is trivial, all testcases will have these 3 distinct sections;
```
// arrange
// act
// assert
```
- do not group features or different behaviours in a single testcase, use separate testcases instead
- when a testcase needs to be executed with different arguments use the parameterization features of the test framework.

