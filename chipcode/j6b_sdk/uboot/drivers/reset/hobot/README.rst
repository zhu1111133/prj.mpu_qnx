J6X reset controller
=====================

Add a new region
----------------

如果需要新增一个sys对应的reset控制，可以参考reset-j6x-perisys-region.c，添加一个新的*region.c.
注意：命名必须为*region，否则需要修改Makefile添加文件编译。

Add a new reset
---------------

使用DECLARE_J6X_RSDEV宏可以添加，在该宏中会把新增的reset内容根据id注册到rs_tree中。
其中DECLARE_J6X_RSDEV宏入参定义依次为：

.. code:: C

	_name		/*Reset name*/
	_id			/*Reset id*/
	_regbase	/*Reset base addr*/
	_regsize	/*Reg size*/
	_reset_off	/*Reset reg offset*/
	_reset_bit	/*Reset control bit*/
	_need_idle	/*Determine whether to enter the idle state before reset*/
	_idle_num	/*If _need_idle, indicates the number that needs to enter idle; or 0*/
	_idle		/*If _need_idle, register information related to idle; or NULL*/