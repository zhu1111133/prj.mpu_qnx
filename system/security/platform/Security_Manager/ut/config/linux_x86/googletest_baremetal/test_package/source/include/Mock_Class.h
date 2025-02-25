/*
 ============================================================================
 Project	 	: P18-0452
 Name        	: Mock_Class.h
 Author      	: seneos GmbH - DST
 Date			: 03.12.18
 Version     	: 0.2
 Git commit		:
 Copyright   	: copyright 2018 - seneos GmbH
 Description 	: Testproject for gmock functions
				  This file contains the class definition used by gmock framework for the C++ programming language.
 ============================================================================
 */
/** @file Mock_Class.h
 * /brief Definition of mockable class to be tested for tool qualification.
 *
 *
 * @addtogroup Mock_Class
 *
 * | Version | Date       | Description                                   	| Author         |
 * | :----:  | :--------  | :-----------------------------------          	| :------------- |
 * | 0.1     | 24.07.18   | Initial Version of Test Class Header File      	| D. Stolp   	 |
 * | 0.2     | 11.12.18   | Rework Layout and grouping				      	| M. Ruebesam  	 |
 *
 * @{
 */

#ifndef MOCK_CLASS_H_
#define MOCK_CLASS_H_

#include <vector>

struct testStruct_t{
		int i_var;
		std::vector<int> struct_vector;
	};

/** \brief This is a class which will be mocked by gmock
 * \Author DST
 * \Status done
 * \Req 
 * \Reviewer MRU
 */
class Mock_Class {
public:

/** \brief
	 * This is the class which will be mocked by gmock.
	 *
	 * \Author DST
	 * \Status done
	 * \Req SysRS_0144 \Req SysRS_0145 \Req SysRS_0146 \Req SysRS_0147 \Req SysRS_0148
	 * \Req SysRS_0149 \Req SysRS_0150 \Req SysRS_0151 \Req SysRS_0152 \Req SysRS_0153
	 * \Req SysRS_0154 \Req SysRS_0155 \Req SysRS_0156 \Req SysRS_0157 \Req SysRS_0158
	 * \Req SysRS_0159 \Req SysRS_0160 \Req SysRS_0161 \Req SysRS_0162 \Req SysRS_0163
	 * \Req SysRS_0164 \Req SysRS_0165 \Req SysRS_0166 \Req SysRS_0167 \Req SysRS_0168
	 * \Req SysRS_0169 \Req SysRS_0170 \Req SysRS_0171 \Req SysRS_0172 \Req SysRS_0173
	 * \Req SysRS_0174 \Req SysRS_0175 \Req SysRS_0176 \Req SysRS_0177 \Req SysRS_0178
	 * \Req SysRS_0179 \Req SysRS_0180 \Req SysRS_0181 \Req SysRS_0182 \Req SysRS_0183
	 * \Req SysRS_0184 \Req SysRS_0185 \Req SysRS_0186 \Req SysRS_0187 \Req SysRS_0188
	 * \Req SysRS_0189 \Req SysRS_0190 \Req SysRS_0191 \Req SysRS_0192 \Req SysRS_0193
	 * \Req SysRS_0194 \Req SysRS_0195 \Req SysRS_0196 \Req SysRS_0197 \Req SysRS_0198
	 * \Req SysRS_0199 \Req SysRS_0200 \Req SysRS_0201 \Req SysRS_0202 \Req SysRS_0203
	 * \Req SysRS_0204 \Req SysRS_0205 \Req SysRS_0206 \Req SysRS_0207 \Req SysRS_0208
	 * \Req SysRS_0209 \Req SysRS_0210 \Req SysRS_0211 \Req SysRS_0212 \Req SysRS_0213
	 * \Req SysRS_0214 \Req SysRS_0215 \Req SysRS_0216 \Req SysRS_0217 \Req SysRS_0218
	 * \Req SysRS_0219 \Req SysRS_0220 \Req SysRS_0221 \Req SysRS_0222 \Req SysRS_0223
	 * \Req SysRS_0224 \Req SysRS_0225 \Req SysRS_0226 \Req SysRS_0227 \Req SysRS_0228
	 * \Req SysRS_0229 \Req SysRS_0230 \Req SysRS_0231 \Req SysRS_0232 \Req SysRS_0233
	 * \Req SysRS_0234 \Req SysRS_0235 \Req SysRS_0236 \Req SysRS_0237 \Req SysRS_0238
	 * \Req SysRS_0239 \Req SysRS_0240 \Req SysRS_0241 \Req SysRS_0242 \Req SysRS_0243
	 * \Req SysRS_0244 \Req SysRS_0245 \Req SysRS_0246 \Req SysRS_0247 \Req SysRS_0248
	 * \Req SysRS_0249 \Req SysRS_0250 \Req SysRS_0251 \Req SysRS_0252 \Req SysRS_0253
	 * \Req SysRS_0254 \Req SysRS_0255 \Req SysRS_0256 \Req SysRS_0257 \Req SysRS_0258
	 * \Req SysRS_0259 \Req SysRS_0260 \Req SysRS_0261 \Req SysRS_0262 \Req SysRS_0263
	 * \Req SysRS_0264 \Req SysRS_0265 \Req SysRS_0266 \Req SysRS_0267 \Req SysRS_0268
	 * \Req SysRS_0269 \Req SysRS_0270 \Req SysRS_0271 \Req SysRS_0272 \Req SysRS_0273
	 * \Req SysRS_0274 \Req SysRS_0275 \Req SysRS_0276 \Req SysRS_0277 \Req SysRS_0278
	 * \Req SysRS_0279 \Req SysRS_0280 \Req SysRS_0281 \Req SysRS_0282 \Req SysRS_0283
	 * \Req SysRS_0284 \Req SysRS_0285 \Req SysRS_0286 \Req SysRS_0287 \Req SysRS_0288
	 * \Req SysRS_0289 \Req SysRS_0290 \Req SysRS_0291 \Req SysRS_0292 \Req SysRS_0293
	 * \Req SysRS_0294 \Req SysRS_0295 \Req SysRS_0296 \Req SysRS_0297 \Req SysRS_0298
	 * \Req SysRS_0299 \Req SysRS_0300 \Req SysRS_0301 \Req SysRS_0302 \Req SysRS_0303
	 * \Req SysRS_0304 \Req SysRS_0305 \Req SysRS_0306 \Req SysRS_0307 \Req SysRS_0308
	 * \Req SysRS_0309 \Req SysRS_0310 \Req SysRS_0311 \Req SysRS_0312 \Req SysRS_0313
	 * 
 	 * \Reviewer MRU
	 *
	 */
	Mock_Class();
	
	Mock_Class(int init_value);
	virtual ~Mock_Class(); 

	bool setValue(int new_value);
	int getValue();
	void increment(int value);
	int overload_fct(int x);
	int overload_fct(double x);
	const int constantFct();
	int changeCallType();
	const int changeConstCallType();
	void voidfct();
	template <class Elem> Elem templateFct();
	template <class Elem> const Elem templateFctConst();
	int twoParams(int x, int y);
	bool operator == (const Mock_Class& rhs);
	bool operator < (const Mock_Class& rhs);

private:
	int private_var = 0;
};

/** @} */
#endif /* MOCK_CLASS_H_ */
