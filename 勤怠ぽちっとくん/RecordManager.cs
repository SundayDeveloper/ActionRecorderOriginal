using System;
using System.Collections.Generic;
using System.IO;

namespace TimerRecorder
{
    public class RecordManager
    {
        public sealed class Event
        {
            public string Name;
            public string Description;
            public DateTime BeginDate;
            public DateTime EndDate;
            public TimeSpan Span;
        }

        [Flags]
        private enum SearchType
        {
            ByName = 0x01,
            ByBeginDate = 0x02,
            ByTerm = 0x04
        }

        private List<Event> eventData = new List<Event>();

        public void ClearEvents()
        {
            eventData.Clear();
            eventData = new List<Event>();
        }

        public void AddEvent(Event newEvent)
        {
            int index = GetInsertIndex(newEvent.BeginDate);

            newEvent.Span = TimeSpan.Zero;
            eventData.Insert(index, newEvent);

            if (GetNumberOfEvents() == 1)
            {
                return;
            }

            if (index > 0)
            {
                Event previousEvent = eventData[index - 1];
                if (previousEvent.Name == newEvent.Name)
                {
                    eventData.RemoveAt(index);
                    return;
                }

                previousEvent.EndDate = newEvent.BeginDate;
                previousEvent.Span = previousEvent.EndDate.Subtract(previousEvent.BeginDate);
            }

            if (index < GetNumberOfEvents() - 1)
            {
                Event nextEvent = eventData[index + 1];
                if (nextEvent.Name == newEvent.Name)
                {
                    eventData.RemoveAt(index + 1);
                }

                if (index + 1 >= GetNumberOfEvents())
                {
                    return;
                }

                newEvent.EndDate = nextEvent.BeginDate;
                newEvent.Span = newEvent.EndDate.Subtract(newEvent.BeginDate);
            }
        }

        public void AddEvent(string newEventName, DateTime beginDate)
        {
            Event newEvent = new Event
            {
                Name = newEventName,
                BeginDate = new DateTime(
                    beginDate.Year,
                    beginDate.Month,
                    beginDate.Day,
                    beginDate.Hour,
                    beginDate.Minute,
                    0)
            };
            AddEvent(newEvent);
        }

        public void AddEvent(string newEventName)
        {
            AddEvent(newEventName, DateTime.Now);
        }

        public int GetInsertIndex(DateTime beginDate)
        {
            int numberOfEvents = GetNumberOfEvents();
            if (numberOfEvents == 0)
            {
                return 0;
            }

            Event firstEvent = eventData[0];
            if (firstEvent.BeginDate.CompareTo(beginDate) > 0)
            {
                return 0;
            }

            Event lastEvent = eventData[numberOfEvents - 1];
            if (lastEvent.BeginDate.CompareTo(beginDate) < 0)
            {
                return numberOfEvents;
            }

            for (int index = eventData.Count - 1; index >= 0; index--)
            {
                Event existingEvent = eventData[index];
                if (existingEvent.BeginDate.CompareTo(beginDate) <= 0)
                {
                    return index + 1;
                }
            }

            return 0;
        }

        public int GetNumberOfEvents()
        {
            return eventData.Count;
        }

        public Event GetEvent(int index)
        {
            return index >= eventData.Count ? null : eventData[index];
        }

        private static bool NameMatch(Event examinedEvent, string name)
        {
            return name == examinedEvent.Name;
        }

        private static bool DateMatch(Event examinedEvent, DateTime date)
        {
            return date.ToString("yyyy/MM/dd") == examinedEvent.BeginDate.ToString("yyyy/MM/dd");
        }

        private static bool TermMatch(Event examinedEvent, DateTime beginDate, DateTime endDate)
        {
            return examinedEvent.BeginDate >= beginDate && examinedEvent.BeginDate <= endDate;
        }

        private TimeSpan GetSpan(string eventName, DateTime beginDate, DateTime endDate, SearchType searchType)
        {
            TimeSpan span = TimeSpan.Zero;
            foreach (Event examinedEvent in eventData)
            {
                if (searchType.HasFlag(SearchType.ByName) && !NameMatch(examinedEvent, eventName))
                {
                    continue;
                }

                if (searchType.HasFlag(SearchType.ByBeginDate) && !DateMatch(examinedEvent, beginDate))
                {
                    continue;
                }

                if (searchType.HasFlag(SearchType.ByTerm) && !TermMatch(examinedEvent, beginDate, endDate))
                {
                    continue;
                }

                span = span.Add(examinedEvent.Span);
            }

            return span;
        }

        private string[] GetEventName(DateTime beginDate, DateTime endDate, SearchType searchType)
        {
            if (eventData.Count == 0)
            {
                return new string[0];
            }

            List<string> names = new List<string>();
            foreach (Event examinedEvent in eventData)
            {
                if (searchType.HasFlag(SearchType.ByTerm) && !TermMatch(examinedEvent, beginDate, endDate))
                {
                    continue;
                }

                if (searchType.HasFlag(SearchType.ByBeginDate) && !DateMatch(examinedEvent, beginDate))
                {
                    continue;
                }

                if (!names.Contains(examinedEvent.Name))
                {
                    names.Add(examinedEvent.Name);
                }
            }

            return names.ToArray();
        }

        public string[] GetEventName()
        {
            return GetEventName(DateTime.MinValue, DateTime.MinValue, 0);
        }

        public string[] GetEventName(DateTime beginDate)
        {
            return GetEventName(beginDate, DateTime.MinValue, SearchType.ByBeginDate);
        }

        public string[] GetEventName(DateTime beginDate, DateTime endDate)
        {
            return GetEventName(beginDate, endDate.AddDays(1), SearchType.ByTerm);
        }

        public TimeSpan GetSpan(string eventName)
        {
            return GetSpan(eventName, DateTime.MinValue, DateTime.MinValue, SearchType.ByName);
        }

        public TimeSpan GetSpan(string eventName, DateTime beginDate)
        {
            return GetSpan(eventName, beginDate, DateTime.MinValue, SearchType.ByName | SearchType.ByBeginDate);
        }

        public TimeSpan GetSpan(string eventName, DateTime beginDate, DateTime endDate)
        {
            return GetSpan(eventName, beginDate, endDate.AddDays(1), SearchType.ByName | SearchType.ByTerm);
        }

        public void SaveEventFile(string filename)
        {
            using (StreamWriter writer = new StreamWriter(filename))
            {
                foreach (Event eventDatum in eventData)
                {
                    writer.WriteLine(eventDatum.BeginDate);
                    writer.WriteLine(eventDatum.Name);
                    writer.WriteLine(eventDatum.Description);
                }
            }
        }

        public void LoadEventFile(string filename)
        {
            eventData.Clear();
            eventData = new List<Event>();

            if (!File.Exists(filename))
            {
                return;
            }

            using (StreamReader reader = new StreamReader(filename))
            {
                while (!reader.EndOfStream)
                {
                    Event newEvent = new Event
                    {
                        BeginDate = DateTime.Parse(reader.ReadLine()),
                        Name = reader.ReadLine(),
                        Description = reader.ReadLine()
                    };
                    AddEvent(newEvent);
                }
            }
        }

        public static bool IsNull(RecordManager manager)
        {
            return manager == null;
        }
    }
}
