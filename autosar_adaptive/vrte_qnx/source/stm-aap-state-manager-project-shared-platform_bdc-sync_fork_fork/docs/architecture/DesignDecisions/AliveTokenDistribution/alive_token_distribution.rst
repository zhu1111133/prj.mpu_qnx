.. _alive_toke_distribution_design_decision-reference-label:

************************
Alive Token Distribution
************************

.. des_dec:: Alive Token Distribution
    :id: DD_ALIVE_TOKEN_DISTRIBUTION
    :status: accepted
    :relates_to: SC_STM_SUPERVISION_HANDLER
    

        A so called **Alive-Token** which is created by a central provider and periodically sent to other concurrent execution contexts to verify their reactivity can be handled by different distribution strategies.

        **Alternative Alive-Token distribution stategies**

            **Asynchronous (parallel)**

                For the asynchronous Alive-Token distribution the provider creates **multiple tokens** at once and sends a token to each of the concurrent execution contexts.

                The provider creates and sends a new set of tokens in a rate of **period-time** and expects to receive the response tokens from all concurrent execution contexts within the **response-time** before the next period starts.

                .. image:: alive_token_distribution_asynchronous.png

            **Synchronous (sequential)**

                For the synchronous Alive-Token distribution the provider creates **only one** token at a time and sends this token to the first receiver in the chain of concurrent execution contexts.

                The same token is handed over from one execution context to the next until the last receiver of the chain passes the token back to the provider.

                The provider creates a new token in a rate of **period-time** and expects to receive the response token from the last receiver in the chain of concurrent execution contexts within the **response-time** before the next period starts.

                .. image:: alive_token_distribution_synchronous.png
        
        **Decision**

            Asynchronous (parallel)

        **Reason for the decision**

            With the asynchronous approach the **period-time** can be adapted/configured to the **response-time** of exactly that execution context which consumes the most CPU time (needs longest) before it is able to send the response token.

            The achievable **response-time** of the asynchronous approach is significantly shorter than the **response-time** of the synchronous approach (here the **response-time** is an accumulation of all concurrent execution contexts).

            As the asynchronous approach deals with multiple tokens which are individual for each execution context it is easier to determine the concrete execution context which broke the timing constraints.

            With the asynchronous approach an execution context itself doesn't need to know any of the other execution contexts as it doesn't need to forward an Alive-Token to them. This reduces the complexity of the Alive-Token distribution.
