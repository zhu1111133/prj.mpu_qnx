#include "matchers.hpp"

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1062
* \Reviewer DST
*
* \hideinitializer

| Testobject            | ContainerMatchers.ContainerEq001          |
| :------------------- 	| :---------------------------------------	|
| Author               	| R.Brandner                                |
| Last Change          	| 22.11.2018                                |



 * Test Container Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class with the used method is defined
 * - <b>Test-Goal:</b>
 * 	- Checks if each element matches a expected statement.
 * - <b>Test-Steps:</b>
 * 	- Instantiate two containers with values
 *  - Check if container 1 contains the values of container b
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(ContainerMatchers, ContainerEq001P) {
  vector<int> container_1;
  vector<int> container_2;

  for (auto &wert : container_1) {
    static int i = 0;
    wert = i++;
  }

  for (auto &wert : container_2) {
    static int i = 0;
    wert = i++;
  }

  EXPECT_THAT(container_1, ContainerEq(container_2));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________fail
* \Req SysRS_1062
* \Reviewer DST
*
* \hideinitializer

| Testobject            | ContainerMatchers.ContainerEq002          |
| :------------------- 	| :---------------------------------------	|
| Author               	| R.Brandner                                |
| Last Change          	| 22.11.2018                                |



 * Test Container Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class with the used method is defined
 * - <b>Test-Goal:</b>
 * 	- Checks if each element matches a expected statement.
 * - <b>Test-Steps:</b>
 * 	- Instantiate two containers with values
 *  - Check if container 1 contains the values of container b
 * - <b>Expected Result:</b>
 *  - FAIL
 *  \latexonly \newpage \endlatexonly
 */
TEST(ContainerMatchers, ContainerEq002F) {
  vector<int> container_1;
  vector<int> container_2;
  int size = 10;
  container_1.resize(size);
  container_2.resize(size);

  for (auto &wert : container_1) {
    static int i = 0;
    wert = i++;
  }

  for (auto &wert : container_2) {
    static int i = 1;
    wert = i++;
  }

  EXPECT_THAT(container_1, ContainerEq(container_2));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1075 \Req SysRS_1076
* \Reviewer DST
*
* \hideinitializer

| Testobject            | ContainerMatchers.ContainerEq002          |
| :------------------- 	| :---------------------------------------	|
| Author               	| R.Brandner                                |
| Last Change          	| 22.11.2018                                |



 * Test Container Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- None
 * - <b>Test-Goal:</b>
 * 	- Checks if each element matches an expected statement.
 * - <b>Test-Steps:</b>
 * 	- Create two two-dimensional containers and instantiate it with values
 *  - Check whether the containers are equal
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(ContainerMatchers, ContainerEq003P) {
  int no_of_cols = 5;
  int no_of_rows = 10;
  int initial_value = 0;
  std::vector<std::vector<int>> matrix_1, matrix_2;
  matrix_1.resize(no_of_rows, std::vector<int>(no_of_cols, initial_value));
  matrix_2.resize(no_of_rows, std::vector<int>(no_of_cols, initial_value));
  for (int row = 0; row < no_of_rows; row++) {
    for (int col = 0; col < no_of_cols; col++) {
      matrix_1[row][col] = row * col;
    }
  }
  for (int row = 0; row < no_of_rows; row++) {
    for (int col = 0; col < no_of_cols; col++) {
      matrix_2[row][col] = row * col;
    }
  }
  EXPECT_THAT(matrix_1, ContainerEq(matrix_2));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1063
* \Reviewer DST
*
* \hideinitializer

| Testobject            | ContainerMatchers.Contains001             |
| :------------------- 	| :---------------------------------------	|
| Author               	| R.Brandner                                |
| Last Change          	| 22.11.2018                                |



 * Test Container Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class with the used method is defined
 * - <b>Test-Goal:</b>
 * 	- Checks if each element matches a expected statement.
 * - <b>Test-Steps:</b>
 * 	- Instantiate a container with some values
 *  - Check if container 1 contains a value
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(ContainerMatchers, Contains001P) {
  vector<int> container;
  int size = 10;
  container.resize(size);

  for (auto &wert : container) {
    static int i = 0;
    wert = i++;
  }
  EXPECT_THAT(container, Contains(7));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________fail
* \Req SysRS_1063
* \Reviewer DST
*
* \hideinitializer

| Testobject            | ContainerMatchers.Contains002             |
| :------------------- 	| :---------------------------------------	|
| Author               	| R.Brandner                                |
| Last Change          	| 22.11.2018                                |



 * Test Container Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class with the used method is defined
 * - <b>Test-Goal:</b>
 * 	- Checks if each element matches a expected statement.
 * - <b>Test-Steps:</b>
 * 	- Instantiate a container with some values
 *  - Check if container 1 contains a value
 * - <b>Expected Result:</b>
 *  - FAIL
 *  \latexonly \newpage \endlatexonly
 */
TEST(ContainerMatchers, Contains002F) {
  vector<int> container;
  int size = 10;
  container.resize(size);

  for (auto &wert : container) {
    static int i = 8;
    wert = i++;
  }
  EXPECT_THAT(container, Contains(7));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1064
* \Reviewer DST
*
* \hideinitializer

| Testobject            | ContainerMatchers.Each001                 |
| :------------------- 	| :---------------------------------------	|
| Author               	| R.Brandner                                |
| Last Change          	| 22.11.2018                                |



 * Test Container Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class with the used method is defined
 * - <b>Test-Goal:</b>
 * 	- Checks if each element matches a expected statement.
 * - <b>Test-Steps:</b>
 * 	- Instantiate a container with some values
 *  - Check if each value of the container is 3
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(ContainerMatchers, Each001P) {
  vector<int> container;
  int size = 10;
  container.resize(size);

  for (auto &wert : container) {
    wert = 3;
  }
  EXPECT_THAT(container, Each(3));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1064
* \Reviewer DST
*
* \hideinitializer

| Testobject            | ContainerMatchers.Each002                 |
| :------------------- 	| :---------------------------------------	|
| Author               	| R.Brandner                                |
| Last Change          	| 22.11.2018                                |



 * Test Container Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class with the used method is defined
 * - <b>Test-Goal:</b>
 * 	- Checks if each element matches a expected statement.
 * - <b>Test-Steps:</b>
 * 	- Instantiate a container with some values
 *  - Check if each value of a container is greater than 2
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(ContainerMatchers, Each002P) {
  vector<int> container;
  int size = 10;
  container.resize(size);

  for (auto &wert : container) {
    static int i = 3;
    wert = i++;
  }
  EXPECT_THAT(container, Each(Gt(2)));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________fail
* \Req SysRS_1064
* \Reviewer DST
*
* \hideinitializer

| Testobject            | ContainerMatchers.Each003                 |
| :------------------- 	| :---------------------------------------	|
| Author               	| R.Brandner                                |
| Last Change          	| 22.11.2018                                |


 * Test Container Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class with the used method is defined
 * - <b>Test-Goal:</b>
 * 	- Checks if each element matches a statement.
 * - <b>Test-Steps:</b>
 * 	- Instantiate a container with some values
 *  - Check if each value of a container is greater than 2
 * - <b>Expected Result:</b>
 *  - FAIL
 *  \latexonly \newpage \endlatexonly
 */
TEST(ContainerMatchers, Each003F) {
  vector<int> container;
  int size = 10;
  container.resize(size);

  for (auto &wert : container) {
    static int i = 0;
    wert = i++;
  }
  EXPECT_THAT(container, Each(Gt(2)));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1065
* \Reviewer DST
*
* \hideinitializer

| Testobject            | ContainerMatchers.ElementsAre001          |
| :------------------- 	| :---------------------------------------	|
| Author               	| R.Brandner                                |
| Last Change          	| 22.11.2018                                |



 * Test Container Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class with the used method is defined
 * - <b>Test-Goal:</b>
 * 	- Checks if each element matches a expected statement.
 * - <b>Test-Steps:</b>
 * 	- Instantiate a container with some values
 *  - Check if elements in container are the expected ones.
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(ContainerMatchers, ElementsAre001P) {
  vector<int> container = {1, 2, 3};

  EXPECT_THAT(container, ElementsAre(1, 2, 3));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________fail
* \Req SysRS_1065
* \Reviewer DST
*
* \hideinitializer

| Testobject            | ContainerMatchers.ElementsAre002          |
| :------------------- 	| :---------------------------------------	|
| Author               	| R.Brandner                                |
| Last Change          	| 22.11.2018                                |


 * Test Container Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class with the used method is defined
 * - <b>Test-Goal:</b>
 * 	- Checks if each element matches a expected statement.
 * - <b>Test-Steps:</b>
 * 	- Instantiate a container with some values
 *  - Check if elements in container are the expected ones.
 * - <b>Expected Result:</b>
 *  - FAIL
 *  \latexonly \newpage \endlatexonly
 */
TEST(ContainerMatchers, ElementsAre002F) {
  vector<int> container = {3, 2, 1};

  EXPECT_THAT(container, ElementsAre(1, 2, 3));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1066
* \Reviewer DST
*
* \hideinitializer

| Testobject            | ContainerMatchers.ElementsAreArray001     |
| :------------------- 	| :---------------------------------------	|
| Author               	| R.Brandner                                |
| Last Change          	| 22.11.2018                                |



 * Test Container Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class with the used method is defined
 * - <b>Test-Goal:</b>
 * 	- Checks if each element matches a expected statement.
 * - <b>Test-Steps:</b>
 * 	- Instantiate a container with some values
 *  - Check if elements in container are the expected ones.
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(ContainerMatchers, ElementsAreArray001P) {
  int array[] = {1, 2, 3};

  EXPECT_THAT(array, ElementsAre(1, 2, 3));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________fail
* \Req SysRS_1066
* \Reviewer DST
*
* \hideinitializer

| Testobject            | ContainerMatchers.ElementsAreArray002     |
| :------------------- 	| :---------------------------------------	|
| Author               	| R.Brandner                                |
| Last Change          	| 22.11.2018                                |


 * Test Container Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class with the used method is defined
 * - <b>Test-Goal:</b>
 * 	- Checks if each element matches a expected statement.
 * - <b>Test-Steps:</b>
 * 	- Instantiate a container with some values
 *  - Check if elements in container are the expected ones.
 * - <b>Expected Result:</b>
 *  - Fail, wrong order
 *  \latexonly \newpage \endlatexonly
 */
TEST(ContainerMatchers, ElementsAreArray002F) {
  int array[] = {3, 2, 1};

  EXPECT_THAT(array, ElementsAre(1, 2, 3));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1067
* \Reviewer DST
*
* \hideinitializer

| Testobject            | ContainerMatchers.IsEmpty001              |
| :------------------- 	| :---------------------------------------	|
| Author               	| R.Brandner                                |
| Last Change          	| 22.11.2018                                |


 * Test Container Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class with the used method is defined
 * - <b>Test-Goal:</b>
 * 	- Checks if each element matches a expected statement.
 * - <b>Test-Steps:</b>
 * 	- Instantiate a container with some values
 *  - Check if container is empty.
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(ContainerMatchers, IsEmpty001P) {
  vector<int> container;

  EXPECT_THAT(container, IsEmpty());
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________fail
* \Req SysRS_1067
* \Reviewer DST
*
* \hideinitializer

| Testobject            | ContainerMatchers.IsEmpty002              |
| :------------------- 	| :---------------------------------------	|
| Author               	| R.Brandner                                |
| Last Change          	| 22.11.2018                                |



 * Test Container Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class with the used method is defined
 * - <b>Test-Goal:</b>
 * 	- Checks if each element matches a expected statement.
 * - <b>Test-Steps:</b>
 * 	- Instantiate a container with some values
 *  - Check if container is empty.
 * - <b>Expected Result:</b>
 *  - Fail
 *  \latexonly \newpage \endlatexonly
 */
TEST(ContainerMatchers, IsEmpty002F) {
  vector<int> container = {1, 2, 3};
  EXPECT_THAT(container, IsEmpty());
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1068
* \Reviewer DST
*
* \hideinitializer

| Testobject            | ContainerMatchers.Pointwise001            |
| :------------------- 	| :---------------------------------------	|
| Author               	| R.Brandner                                |
| Last Change          	| 22.11.2018                                |



 * Test Container Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class with the used method is defined
 * - <b>Test-Goal:</b>
 * 	- Checks if each element matches a expected statement.
 * - <b>Test-Steps:</b>
 * 	- Instantiate a container with some values
 *  - Check if a expectation is pointwise valid for elements of container 1 and
container 2
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(ContainerMatchers, Pointwise001P) {
  vector<int> container_1 = {1, 2, 3};
  vector<int> container_2 = {1, 2, 3};
  EXPECT_THAT(container_1, Pointwise(Eq(), container_2));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________fail
* \Req SysRS_1068
* \Reviewer DST
*
* \hideinitializer

| Testobject            | ContainerMatchers.Pointwise002            |
| :------------------- 	| :---------------------------------------	|
| Author               	| R.Brandner                                |
| Last Change          	| 22.11.2018                                |



 * Test Container Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class with the used method is defined
 * - <b>Test-Goal:</b>
 * 	- Checks if each element matches a expected statement.
 * - <b>Test-Steps:</b>
 * 	- Instantiate a container with some values
 *  - Check if a expectation is pointwise valid for elements of container 1 and
container 2
 * - <b>Expected Result:</b>
 *  - Fail
 *  \latexonly \newpage \endlatexonly
 */
TEST(ContainerMatchers, Pointwise002F) {
  vector<int> container_1 = {1, 2, 3};
  vector<int> container_2 = {1, 2, 2};
  EXPECT_THAT(container_1, Pointwise(Eq(), container_2));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1069
* \Reviewer DST
*
* \hideinitializer

| Testobject            | ContainerMatchers.SizeIs001               |
| :------------------- 	| :---------------------------------------	|
| Author               	| R.Brandner                                |
| Last Change          	| 22.11.2018                                |



 * Test Container Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class with the used method is defined
 * - <b>Test-Goal:</b>
 * 	- Checks if each element matches a expected statement.
 * - <b>Test-Steps:</b>
 * 	- Instantiate a container with some values
 *  - Check the size of the container
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(ContainerMatchers, SizeIs001P) {
  vector<int> container;
  vector<int> container_2 = {1, 2, 3};
  EXPECT_THAT(container, SizeIs(0));
  EXPECT_THAT(container_2, SizeIs(3));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________fail
* \Req SysRS_1069
* \Reviewer DST
*
* \hideinitializer

| Testobject            | ContainerMatchers.SizeIs002               |
| :------------------- 	| :---------------------------------------	|
| Author               	| R.Brandner                                |
| Last Change          	| 22.11.2018                                |



 * Test Container Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class with the used method is defined
 * - <b>Test-Goal:</b>
 * 	- Checks if each element matches a expected statement.
 * - <b>Test-Steps:</b>
 * 	- Instantiate a container with some values
 *  - Check the size of the container
 * - <b>Expected Result:</b>
 *  - Fail
 *  \latexonly \newpage \endlatexonly
 */
TEST(ContainerMatchers, SizeIs002F) {
  vector<int> container = {1, 2, 3};
  EXPECT_THAT(container, SizeIs(1));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1070
* \Reviewer DST
*
* \hideinitializer

| Testobject            |  ContainerMatchers.UnorderedElementsAre001|
| :------------------- 	| :---------------------------------------	|
| Author               	| R.Brandner                                |
| Last Change          	| 22.11.2018                                |



 * Test Container Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class with the used method is defined
 * - <b>Test-Goal:</b>
 * 	- Checks if each element matches a expected statement.
 * - <b>Test-Steps:</b>
 * 	- Instantiate a container with some values
 *  - Check if container contains some elements without consideration of the
sequence
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(ContainerMatchers, UnorderedElementsAre001P) {
  vector<int> container = {1, 2, 3};

  EXPECT_THAT(container, UnorderedElementsAre(1, 2, 3));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1070
* \Reviewer DST
*
* \hideinitializer

| Testobject            | ContainerMatchers.UnorderedElementsAre002 |
| :------------------- 	| :---------------------------------------	|
| Author               	| R.Brandner                                |
| Last Change          	| 22.11.2018                                |



 * Test Container Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class with the used method is defined
 * - <b>Test-Goal:</b>
 * 	- Checks if each element matches a expected statement.
 * - <b>Test-Steps:</b>
 * 	- Instantiate a container with some values
 *  - Check if container contains some elements without consideration of the
sequence
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(ContainerMatchers, UnorderedElementsAre002P) {
  vector<int> container = {3, 2, 1};

  EXPECT_THAT(container, UnorderedElementsAre(1, 2, 3));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1070
* \Reviewer DST
*
* \hideinitializer

| Testobject            | ContainerMatchers.UnorderedElementsAre003 |
| :------------------- 	| :---------------------------------------	|
| Author               	| R.Brandner                                |
| Last Change          	| 22.11.2018                                |



 * Test Container Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class with the used method is defined
 * - <b>Test-Goal:</b>
 * 	- Checks if each element matches a expected statement.
 * - <b>Test-Steps:</b>
 * 	- Instantiate a container with some values
 *  - Check if container contains some elements without consideration of the
sequence
 * - <b>Expected Result:</b>
 *  - Pass
 *  \latexonly \newpage \endlatexonly
 */
TEST(ContainerMatchers, UnorderedElementsAre003P) {
  vector<int> container = {1, 2, 3};

  EXPECT_THAT(container, UnorderedElementsAre(Gt(0), Gt(0), Gt(0)));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________fail
* \Req SysRS_1070
* \Reviewer DST
*
* \hideinitializer

| Testobject            | ContainerMatchers.UnorderedElementsAre004 |
| :------------------- 	| :---------------------------------------	|
| Author               	| R.Brandner                                |
| Last Change          	| 22.11.2018                                |



 * Test Container Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class with the used method is defined
 * - <b>Test-Goal:</b>
 * 	- Checks if each element matches a expected statement.
 * - <b>Test-Steps:</b>
 * 	- Instantiate a container with some values
 *  - Check if container contains some elements without consideration of the
sequence
 * - <b>Expected Result:</b>
 *  - Fail
 *  \latexonly \newpage \endlatexonly
 */
TEST(ContainerMatchers, UnorderedElementsAre004F) {
  vector<int> container = {1, 2, 3};

  EXPECT_THAT(container, UnorderedElementsAre(1, 2, 4));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1071
* \Reviewer DST
*
* \hideinitializer

| Testobject            | ContainerMatchers.UnorderedElementsAreArray001|
| :------------------- 	| :---------------------------------------	    |
| Author               	| R.Brandner                                    |
| Last Change          	| 22.11.2018                                    |



 * Test Container Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class with the used method is defined
 * - <b>Test-Goal:</b>
 * 	- Checks if each element matches a expected statement.
 * - <b>Test-Steps:</b>
 * 	- Instantiate a container and an array with some values
 *  - Check if container contains the array
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(ContainerMatchers, UnorderedElementsAreArray001P) {
  int array[] = {1, 2, 3};
  vector<int> container = {1, 2, 3};

  EXPECT_THAT(container, UnorderedElementsAreArray(array));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1071
* \Reviewer DST
*
* \hideinitializer

| Testobject            | ContainerMatchers.UnorderedElementsAreArray002|
| :------------------- 	| :---------------------------------------    	|
| Author               	| R.Brandner                                    |
| Last Change          	| 22.11.2018                                    |



 * Test Container Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class with the used method is defined
 * - <b>Test-Goal:</b>
 * 	- Checks if each element matches a expected statement.
 * - <b>Test-Steps:</b>
 * 	- Instantiate a container and an array with some values
 *  - Check if container contains the array
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(ContainerMatchers, UnorderedElementsAreArray002P) {
  int array[] = {3, 2, 1};
  vector<int> container = {1, 2, 3};

  EXPECT_THAT(container, UnorderedElementsAreArray(array));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________fail
* \Req SysRS_1071
* \Reviewer DST
*
* \hideinitializer

| Testobject            | ContainerMatchers.UnorderedElementsAreArray003|
| :------------------- 	| :---------------------------------------	    |
| Author               	| R.Brandner                                    |
| Last Change          	| 22.11.2018                                    |



 * Test Container Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class with the used method is defined
 * - <b>Test-Goal:</b>
 * 	- Checks if each element matches a expected statement.
 * - <b>Test-Steps:</b>
 * 	- Instantiate a container and an array with some values
 *  - Check if container contains the array
 * - <b>Expected Result:</b>
 *  - Fail
 *  \latexonly \newpage \endlatexonly
 */
TEST(ContainerMatchers, UnorderedElementsAreArray003F) {
  int array[] = {1, 2, 4};
  vector<int> container = {1, 2, 3};
  EXPECT_THAT(container, UnorderedElementsAreArray(array));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1072
* \Reviewer DST
*
* \hideinitializer

| Testobject            | ContainerMatchers.WhenSorted001           |
| :------------------- 	| :---------------------------------------	|
| Author               	| R.Brandner                                |
| Last Change          	| 22.11.2018                                |



 * Test Container Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class with the used method is defined
 * - <b>Test-Goal:</b>
 * 	- Checks if each element matches a expected statement.
 * - <b>Test-Steps:</b>
 * 	- Instantiate two containers with some values
 *  - Check if container1 contains container2 when it is sorted
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(ContainerMatchers, WhenSorted001P) {
  vector<int> container_1 = {1, 2, 3, 2};
  vector<int> container_2 = {1, 2, 2, 3};
  EXPECT_THAT(container_1, WhenSorted(container_2));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________fail
* \Req SysRS_1072
* \Reviewer DST
*
* \hideinitializer

| Testobject            | ContainerMatchers.WhenSorted002           |
| :------------------- 	| :---------------------------------------	|
| Author               	| R.Brandner                                |
| Last Change          	| 22.11.2018                                |



 * Test Container Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class with the used method is defined
 * - <b>Test-Goal:</b>
 * 	- Checks if each element matches a expected statement.
 * - <b>Test-Steps:</b>
 * 	- Instantiate two containers with some values
 *  - Check if container1 contains container2 when it is sorted
 * - <b>Expected Result:</b>
 *  - Fail
 *  \latexonly \newpage \endlatexonly
 */
TEST(ContainerMatchers, WhenSorted002F) {
  vector<int> container_1 = {1, 2, 3, 2};
  vector<int> container_2 = {1, 2, 3, 2};
  EXPECT_THAT(container_1, WhenSorted(container_2));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1073
* \Reviewer DST
*
* \hideinitializer

| Testobject            | ContainerMatchers.WhenSortedBy001         |
| :------------------- 	| :---------------------------------------	|
| Author               	| R.Brandner                                |
| Last Change          	| 22.11.2018                                |



 * Test Container Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class with the used method is defined
 * - <b>Test-Goal:</b>
 * 	- Checks if each element matches a expected statement.
 * - <b>Test-Steps:</b>
 * 	- Instantiate two containers with some values
 *  - Check if container1 contains container2 when it is sorted with the given
comparator
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(ContainerMatchers, WhenSortedBy001P) {
  vector<int> container_1 = {1, 2, 3, 2};
  vector<int> container_2 = {3, 2, 2, 1};

  EXPECT_THAT(container_1, WhenSortedBy(std::greater<int>(), container_2));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________fail
* \Req SysRS_1073
* \Reviewer DST
*
* \hideinitializer

| Testobject            | ContainerMatchers.WhenSortedBy002         |
| :------------------- 	| :---------------------------------------	|
| Author               	| R.Brandner                                |
| Last Change          	| 22.11.2018                                |



 * Test Container Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class with the used method is defined
 * - <b>Test-Goal:</b>
 * 	- Checks if each element matches a expected statement.
 * - <b>Test-Steps:</b>
 * 	- Instantiate two containers with some values
 *  - Check if container1 contains container2 when it is sorted with the given
comparator
 * - <b>Expected Result:</b>
 *  - Fail
 *  \latexonly \newpage \endlatexonly
 */
TEST(ContainerMatchers, WhenSortedBy002F) {
  vector<int> container_1 = {1, 2, 3, 2};
  vector<int> container_2 = {1, 2, 2, 3};
  EXPECT_THAT(container_1, WhenSortedBy(std::greater<int>(), container_2));
}
