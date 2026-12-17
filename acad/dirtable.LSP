(defun C:gentable ( / filename
		       file_desk
		       fileline
		       vertexcounter
		       string_ctr1
		       string_ctr2
                       cur_ctr
		       cur_x
		       cur_y
		       ctr_list
		       x_list
		       y_list
		       temp_point
		       last_sel
		       max_x
		       min_x
		       max_y
		       min_y
		       cent_x
		       cent_y
		       text_align
		       text_x
		       text_y
		       table_x
		       table_y
		       table_point
		       curdraw_y
		       start_y
		       ctr
		       distan
		       ang_pt
		       temp_pt1
		       temp_pt2
		       angle_str
		       minute
		       second
		       old_dimzin
		        )
 (setq ctr_list (list ))
 (setq x_list (list ))
  (setq y_list (list ))
  (setq string_ctr1 1)
  (setq string_ctr2 1) 

  (setq filename (getfiled "Выбирете файл" "C:\\ " "gen" (+ 16)))
 

  (setq file_desk (open filename "r") )
(setq fileline (read-line file_desk))
(setq vertexcounter (atoi fileline))



(repeat vertexcounter

 (setq fileline (read-line file_desk)) 

  (while (/= " " (substr fileline string_ctr2 1 ))
  (setq string_ctr2 (1+ string_ctr2))
  )

  (setq cur_ctr (atoi (substr fileline string_ctr1 (- string_ctr2 string_ctr1 ) ))) 
  (setq ctr_list (append ctr_list (list cur_ctr)))
  
  (print cur_ctr)
	 
  (setq string_ctr1 string_ctr2)
  (setq string_ctr2 (1+ string_ctr2))

 (while (/= " " (substr fileline string_ctr2 1 ))
  (setq string_ctr2 (1+ string_ctr2))
  )

  (setq cur_x (atof (substr fileline string_ctr1 (- string_ctr2 string_ctr1 ) )))
  (setq x_list (append x_list (list cur_x) ))  
(princ cur_x)
  (setq string_ctr1 string_ctr2)

(setq cur_y (atof (substr fileline string_ctr2  )) )  
(setq y_list (append y_list (list cur_y)))  
(princ cur_y)
  (setq string_ctr1 1)
  (setq string_ctr2 1) 
  
)
(initget 9)
 (setq table_point (getpoint "Specify top-left point:"))
 (setq table_x (car table_point))
 (setq table_y (cadr table_point))
 ;header
 (DrawLine table_x  table_y  (+ table_x 50)   table_y   "ByLayer"  )
 (DrawLine table_x (- table_y 8) (+ table_x 50)  (- table_y 8)  "ByLayer" )
 (DrawText   "N точки"   (+ table_x 7)   (- table_y 4)   "Middle"   1.5   0   )
 (DrawText    "Длина"    (+ table_x 22)   (- table_y 2)   "Middle"   1.5   0   )
 (DrawText    "линий, м"    (+ table_x 22)   (- table_y 6)   "Middle"   1.5   0   )
 (DrawText    "Дирекционный "    (+ table_x 40)   (- table_y 2)   "Middle"   1.5   0   )
 (DrawText    "угол,град,мин."    (+ table_x 40)   (- table_y 6)   "Middle"   1.5   0   ) 

 (setq old_dimzin (getvar "DIMZIN"))
 (setvar "DIMZIN" 0) 
 (setq curdraw_y (- table_y 12))
 (setq start_y (- table_y 0))
 (setq ctr 1)
 (DrawLine (+ table_x 14) (+ curdraw_y 2) (+ table_x 50)  (+ curdraw_y 2)  "ByLayer" ) 
 (repeat (length x_list)
   (DrawLine table_x curdraw_y (+ table_x 14)  curdraw_y  "ByLayer" )
   (DrawLine (+ table_x 14) (- curdraw_y 2) (+ table_x 50)  (- curdraw_y 2)  "ByLayer" )
  
   (DrawText
      (rtos ctr 2 0)
      (+ table_x 7)
      (+ curdraw_y 2)
      "Middle"
      1.5
      0
 
     )
(if (/= ctr (length x_list))
  (progn
   (setq distan (sqrt (+ (* (-(nth ctr x_list)(nth (- ctr 1) x_list)) (-(nth ctr x_list)(nth (- ctr 1) x_list)) )(* (-(nth ctr y_list)(nth (- ctr 1) y_list)) (-(nth ctr y_list)(nth (- ctr 1) y_list)) )  )))
   
  
   (setq temp_pt1 (list (nth (- ctr 1) x_list) (nth (- ctr 1) y_list)  ))
   (setq temp_pt2 (list (nth  ctr  x_list) (nth  ctr  y_list)  ))
   
   (DrawText
      ( rtos  distan 2 2)
      (+ table_x 24)
      (+ curdraw_y 0)
      "Middle"
      1.5
      0
    )
  ; (setq angle_str ( angtos (- 0 (-( angle temp_pt1 temp_pt2) (/  pi 2)) ) 1 4))
  ; (setq string_ctr1 1)
   (setq angle_str ( angtos (- 0 (-( angle temp_pt1 temp_pt2) (/  pi 2)) ) 1 4))
   (setq string_ctr1 1)
   (while (/= (substr angle_str string_ctr1 1) "d") (setq string_ctr1 (1+ string_ctr1)))
   (setq string_ctr2 string_ctr1)
   (while (/= (substr angle_str string_ctr1 1) "\'") (setq string_ctr1 (1+ string_ctr1)))
    (setq minute (atof (substr angle_str (+ string_ctr2 1) (- string_ctr1 string_ctr2 ))))
    (setq second (atof (substr angle_str (+ string_ctr1 1) )))
   (setq angle_str (strcat (substr angle_str 1 (- string_ctr2 1 )) "%%d" (rtos (+ minute (/ second 60)) 2 2)))
   (DrawText
      angle_str
      (+ table_x 40)
      (+ curdraw_y 0)
      "Middle"
      1.5
      0
    )

    
   )
  )

   (setq ctr (1+ ctr))
   (setq curdraw_y (- curdraw_y 4))
 ) 


 (DrawText
     "1"
      (+ table_x 7)
      (+ curdraw_y 2)
      "Middle"
      1.5
      0
     )

 (setq distan (sqrt (+ (* (-(nth 0 x_list)(nth (- (length x_list) 1) x_list)) (-(nth 0 x_list)(nth (- (length x_list) 1) x_list)) )(* (-(nth 0 y_list)(nth (- (length x_list) 1) y_list)) (-(nth 0 y_list)(nth (- (length x_list) 1) y_list)) )  )))
   (DrawText
      ( rtos  distan 2 2)
      (+ table_x 24)
      (+ curdraw_y 4)
      "Middle"
      1.5
      0
 
     )
   (setq temp_pt1 (list (nth (- (length x_list) 1) x_list) (nth (- (length x_list) 1) y_list)  ))
   (setq temp_pt2 (list (nth  0  x_list) (nth  0  y_list)  ))
   (setq angle_str ( angtos (- 0 (-( angle temp_pt1 temp_pt2) (/  pi 2)) ) 1 4))
   (setq string_ctr1 1)
   (while (/= (substr angle_str string_ctr1 1) "d") (setq string_ctr1 (1+ string_ctr1)))
   (setq string_ctr2 string_ctr1)
   (while (/= (substr angle_str string_ctr1 1) "\'") (setq string_ctr1 (1+ string_ctr1)))
    (setq minute (atof (substr angle_str (+ string_ctr2 1) (- string_ctr1 string_ctr2 ))))
    (setq second (atof (substr angle_str (+ string_ctr1 1) )))
   (setq angle_str (strcat (substr angle_str 1 (- string_ctr2 1 )) "%%d" (rtos (+ minute (/ second 60)) 2 2)))

  (DrawText
      angle_str
      (+ table_x 40)
      (+ curdraw_y 4)
      "Middle"
      1.5
      0
 
     )
  
  
 (DrawLine table_x curdraw_y (+ table_x 50)  curdraw_y  "ByLayer" )
 (DrawLine table_x start_y  table_x curdraw_y "ByLayer")
 (DrawLine (+ table_x 14) start_y  (+ table_x 14) curdraw_y "ByLayer")
 (DrawLine (+ table_x 30) start_y  (+ table_x 30) curdraw_y "ByLayer")  
 (DrawLine (+ table_x 50) start_y  (+ table_x 50) curdraw_y "ByLayer")  
 
 (setvar "DIMZIN" old_dimzin)

)



;|(defun DrawText ( pText pX0 pY0 pJustify pHeight pAngle / auto_p0)

	(setq auto_p0 (list pX0 pY0))

  	(command "text")
		(command "J" pJustify)
  		(command auto_p0)
		(command pHeight)
  		(command pAngle)
  		(command pText)
  	(command "")

)|;

(defun DrawText ( pText pX0 pY0 pJustify pHeight pAngle / auto_p0 72group 73group 40height 50angle )

	;(setq auto_p0 (list pX0 pY0))
        (setq 50angle (cons '50 (/ (* pAngle pi) 180)))
        (setq 40height(cons '40 pHeight))
        (if (= pJustify "TL")(progn (setq 72group (cons '72 0) ) (setq 73group (cons '73 3))))
        (if (= pJustify "ML")(progn (setq 72group (cons '72 0) ) (setq 73group (cons '73 2))))
        (if (= pJustify "BL")(progn (setq 72group (cons '72 0) ) (setq 73group (cons '73 1))))
        (if (= pJustify "L")(progn (setq 72group (cons '72 0) ) (setq 73group (cons '73 0))))

        (if (= pJustify "TC")(progn (setq 72group (cons '72 1) ) (setq 73group (cons '73 3))))
        (if (= pJustify "MC")(progn (setq 72group (cons '72 1) ) (setq 73group (cons '73 2))))
        (if (= pJustify "BC")(progn (setq 72group (cons '72 1) ) (setq 73group (cons '73 1))))
        (if (= pJustify "C")(progn (setq 72group (cons '72 1) ) (setq 73group (cons '73 0))))

        (if (= pJustify "TR")(progn (setq 72group (cons '72 2) ) (setq 73group (cons '73 3))))
        (if (= pJustify "MR")(progn (setq 72group (cons '72 2) ) (setq 73group (cons '73 2))))
        (if (= pJustify "BR")(progn (setq 72group (cons '72 2) ) (setq 73group (cons '73 1))))
        (if (= pJustify "R")(progn (setq 72group (cons '72 2) ) (setq 73group (cons '73 0))))

        (if (= pJustify "A")(progn (setq 72group (cons '72 3) ) (setq 73group (cons '73 0))))
        (if (= pJustify "M")(progn (setq 72group (cons '72 4) ) (setq 73group (cons '73 0))))
        (if (= pJustify "Middle")(progn (setq 72group (cons '72 4) ) (setq 73group (cons '73 0))))
        (if (= pJustify "F")(progn (setq 72group (cons '72 5) ) (setq 73group (cons '73 0)))) 

        (entmake (list
                    '(0 . "TEXT")
		     (list 10 pX0 pY0 )
                     40height
		     (cons '1 pText)
		     (list 11 pX0 pY0 )
		     50angle
		     72group
		     73group
                     
		   )) 
        

)



(defun SetLineParams ( LineType )

  	(command "-linetype")
  	(command "S")
  	(command LineType)
  	(command "")

)


(defun DrawLine ( pX0  pY0 pX1 pY1 pLineType / auto_p0 auto_prev_line_type)
 
  

     ( entmake (list '(0 . "LINE" ) (list 10 pX0 pY0) (list 11 pX1 pY1) ) ) 
  	
)

;|(defun DrawLine ( pX0  pY0 pX1 pY1 pLineType / auto_p0 auto_prev_line_type)
 
  	(SetLineParams pLineType)

	(command "_line")
  		(setq auto_p0 (list pX0 pY0))
		(command auto_p0)
  		(setq auto_p0 (list pX1 pY1))
		(command auto_p0)
 	(command "")

  	(SetLineParams "ByLayer")
)|;
