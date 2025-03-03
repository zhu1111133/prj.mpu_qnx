#ifndef DIA_STM_COMPONENT_CLIENT_H_
#define DIA_STM_COMPONENT_CLIENT_H_

namespace dia {

class stmComponentClient
{
public:
   static stmComponentClient* getInstance(const std::string& componentId) {
       if (mpInstance == nullptr) {
           mpInstance = new stmComponentClient();
       }
       return mpInstance;
   }

   static void deleteInstance() {
       if (mpInstance != nullptr) {
           delete mpInstance;
           mpInstance = nullptr;
       }
   }

   virtual ~stmComponentClient() {}

   static stmComponentClient* mpInstance;
};

stmComponentClient* getInstanceOfSTMComponentClient();

void releaseInstanceOfSTMComponentClient();


} // namespace dia
#endif // DIA_STM_COMPONENT_CLIENT_H_
