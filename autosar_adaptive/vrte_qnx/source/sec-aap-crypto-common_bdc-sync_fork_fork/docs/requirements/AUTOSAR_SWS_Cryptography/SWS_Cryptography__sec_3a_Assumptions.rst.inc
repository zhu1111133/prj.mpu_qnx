Assumptions
===========

The `Adaptive Application`_ and `Functional Cluster`_ should not have direct access to keys within its own process. The `FC Crypto`_ and its building blocks mediates for `Adaptive Application`_ and `Functional Cluster`_ access and usage of secret key material. Therefore, the `FC Crypto`_ verifies whether an application or functional cluster is allowed to access a specific cryptographic object, which is stored in the infrastructure of the `FC Crypto`_. This access control mechanism is realized in combination with `IAM`_, where the `FC Crypto`_ acts as a policy enforcment point.

Beside the support of applications and functional clusters, the `FC Crypto`_ provides mechanism to ensure secure communication. The `FC Crypto`_ helps `Adaptive application`_ and `functional cluster`_ to establish secure channels. The `FC Crypto`_ also allows to store data persistent in an encrypted manner.

