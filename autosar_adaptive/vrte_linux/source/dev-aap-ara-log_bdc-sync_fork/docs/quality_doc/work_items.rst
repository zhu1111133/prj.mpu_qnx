##########
Work Items
##########

.. needservice:: cm-service

**********
Linked WIs
**********

Requirements with an "implemented by" relation:

.. needtable::
    :types: sw_req
    :columns: id;status;implemented by
    :style: datatable
    :sort: status

Work items with an "implements" relation:

.. needtable::
    :types: work_item
    :columns: id;wi_id;status;implements;title;wi_link
    :style: datatable
    :sort: status
