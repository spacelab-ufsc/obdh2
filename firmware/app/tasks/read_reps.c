/*
 * read_reps.h
 * 
 * Copyright (C) 2021, SpaceLab.
 * 
 * This file is part of OBDH 2.0.
 * 
 * OBDH 2.0 is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 * 
 * OBDH 2.0 is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 * 
 * You should have received a copy of the GNU General Public License
 * along with OBDH 2.0. If not, see <http://www.gnu.org/licenses/>.
 * 
 */

/**
 * \brief Read REPS data task implementation.
 * 
 * \author Gabriel Mariano Marcelino <gabriel.mm8@gmail.com>
 * \author Pedro Ferrari Barbosa <pedro.ferraribarbosa2007@gmail.com>
 * 
 * \version 1.0.0
 * 
 * \date 2026/12/11
 * 
 * \defgroup read_reps Read REPS
 * \ingroup tasks
 * \{
 */

 #include "read_reps.h"
 #include "startup.h"
 #include <system/sys_log/sys_log.h>

 #include <structs/satellite.h>
 #include <devices/reps/reps.h>

 #define READ_EPS_MAX_RETRIES        (10U)
 #define READ_EPS_RETRY_DELAY_MS     (400U)

 void vTaskReadReps(void *p){
   (void)p;

   /* Wait startup task to finish */
   (void)xEventGroupWaitBits(task_startup_status, TASK_STARTUP_DONE, pdFALSE, pdTRUE, pdMS_TO_TICKS(TASK_READ_REPS_INIT_TIMEOUT_MS));    

   TickType_t last_cycle = xTaskGetTickCount();

   while(1){
      int8_t err = 0;
      uint8_t retry_count = READ_REPS_MAX_RETRIES;

      do {
         err = reps_init();

         if (err != 0)
         {
            retry_count--;
            vTaskDelay(pdMS_TO_TICKS(READ_REPS_RETRY_DELAY_MS));
         }
      } while ((err != 0) && (retry_count > 0U));

      if (retry_count == 0U)
      {
         sys_log_print_event_from_module(SYS_LOG_ERROR, TASK_READ_REPS_NAME, "Max retries reached trying to initialize REPS!!!");
         sys_log_new_line();
      }

      int8_t err = 0;
      uint8_t retry_count = READ_REPS_MAX_RETRIES;

      do {
            err = reps_get_data(&sat_data_buf.reps.data);

            if (err == 0)
            {
                sat_data_buf.reps.timestamp = system_get_time();
            }
            else
            {
                retry_count--;
                vTaskDelay(pdMS_TO_TICKS(READ_EPS_RETRY_DELAY_MS));
            }
      } while ((err != 0) && (retry_count > 0U));
   
      vTaskDelayUntil(&last_cycle, pdMS_TO_TICKS(TASK_READ_EPS_PERIOD_MS));
   }
 }

/** \} End of read_reps group */