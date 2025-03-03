***********
Concurrency
***********

Here you can find how to document the concurrency-related behavior of our API: :linkdoxygen:`Doxygen documentation <annotated.html>`.

.. contents:: Table of Contents
    :depth: 2

The example functions as taken from the Wikipedia `Reentrancy page <https://en.wikipedia.org/w/index.php?title=Reentrancy_(computing)&oldid=1144219450>`_.

Non-reentrant and non-thread-safe functions
===========================================
 
.. code:: C++

    int tmp;

     /**
      * \brief Swaps the contents of the locations x and y.
      * \param int* x - pointer to first location
      * \param int* y - pointer to second location
      * \return void
      * \remark
      * Concurrency: not thread-safe, not reentrant.
      */
    void swap(int* x, int* y)
    {
        tmp = *x;
        *x = *y;
        /* Hardware interrupt might invoke isr() here. */
        *y = tmp;    
    }

    void isr()
    {
        int x = 1, y = 2;
        swap(&x, &y);
    }

Thread-safe functions
=====================

.. code:: C++

    thread_local int tmp;

     /**
      * \brief Swaps the contents of the locations x and y.
      * \param int* x - pointer to first location
      * \param int* y - pointer to second location
      * \return void
      * \remark
      * Concurrency: thread-safe but not reentrant, because \ref isr() could be invoked in the same thread as the currently executing \ref swap(int *, int*).
      */
    void swap(int* x, int* y)
    {
        tmp = *x;
        *x = *y;
        /* Hardware interrupt might invoke isr() here. */
        *y = tmp;    
    }

    void isr()
    {
        int x = 1, y = 2;
        swap(&x, &y);
    }

Reentrant and thread-safe functions
===================================

.. code:: C++

     /**
      * \brief Swaps the contents of the locations x and y.
      * \param int* x - pointer to first location
      * \param int* y - pointer to second location
      * \return void
      * \remark
      * Concurrency: reentrant and thread-safe.
      */
    void swap(int* x, int* y)
    {
        int tmp;
        tmp = *x;
        *x = *y;
        /* Hardware interrupt might invoke isr() here. */
        *y = tmp;
    }

    void isr()
    {
        int x = 1, y = 2;
        swap(&x, &y);
    }
